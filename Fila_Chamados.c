#include <stdio.h>
#include <stdlib.h> // Necessário para usar malloc() e free()
#include "Fila_Chamados.h"

// Aqui, e só aqui, fica a definição da struct (os campos)
struct Fila_Chamados {
    Chamado** elementos; // vetor de PONTEIROS para chamados
    int capacidade;
    int inicio;
    int fim;
    int tamanho;
};

// Cria a fila alocando a memória dinamicamente com base na capacidade informada
Fila_Chamados* criar_fila(int capacidade) {
    if (capacidade <= 0) {
        printf("\n[ERRO] A capacidade da fila precisa ser maior que zero!\n");
        return NULL;
    }

    Fila_Chamados* f = (Fila_Chamados*) malloc(sizeof(Fila_Chamados));

    if (f == NULL) {
        printf("\n[ERRO] Falha ao alocar memoria para a fila!\n");
        return NULL;
    }

    // Aloca espaço para guardar a quantidade solicitada de ponteiros para chamados
    f->elementos = (Chamado**) malloc(capacidade * sizeof(Chamado*));

    if (f->elementos == NULL) {
        printf("\n[ERRO] Falha ao alocar memoria para os elementos da fila!\n");
        free(f); // desfaz a primeira alocação, para não vazar memória
        return NULL;
    }

    f->capacidade = capacidade;
    f->inicio = 0;
    f->fim = 0;
    f->tamanho = 0;

    return f;
}

// Libera a fila: primeiro os chamados que ainda estavam esperando, depois o vetor e por fim a própria fila
void liberar_fila(Fila_Chamados* f) {
    if (f == NULL) {
        return;
    }

    int idx = f->inicio;

    for (int i = 0; i < f->tamanho; i++) {
        destruir_chamado(f->elementos[idx]); // a fila é dona destes chamados
        idx = (idx + 1) % f->capacidade;
    }

    free(f->elementos);
    free(f);
}

// Verifica se a fila está vazia (retorna 1 para sim, 0 para não)
int fila_vazia(const Fila_Chamados* f) {
    return (f->tamanho == 0);
}

// Verifica se a fila atingiu o limite da sua capacidade (retorna 1 para sim, 0 para não)
int fila_cheia(const Fila_Chamados* f) {
    return (f->tamanho >= f->capacidade);
}

// Adiciona um chamado no final da fila (se houver espaço). Retorna 1 se entrou, 0 se a fila estava cheia
int enfileirar_chamado(Fila_Chamados* f, Chamado* c) {
    if (fila_cheia(f)) {
        printf("\n[ERRO] A fila de chamados esta cheia!\n");
        return 0;
    }

    // Guarda o ponteiro do chamado na posição 'fim' do vetor
    f->elementos[f->fim] = c;

    // Lógica de fila circular utilizando a capacidade dinâmica
    f->fim = (f->fim + 1) % f->capacidade;
    f->tamanho++;

    return 1;
}

// Remove e devolve o primeiro chamado da fila. Quem recebe passa a ser o dono dele
Chamado* desenfileirar_chamado(Fila_Chamados* f) {
    if (fila_vazia(f)) {
        printf("\n[AVISO] Nao ha chamados pendentes na fila.\n");
        return NULL; // no lugar do antigo "id -1": NULL já indica que não há chamado
    }

    // Pega o chamado que está no início da fila
    Chamado* c = f->elementos[f->inicio];

    // Avança o ponteiro do início de forma circular
    f->inicio = (f->inicio + 1) % f->capacidade;
    f->tamanho--;

    return c;
}

void listar_chamados(const Fila_Chamados* f) {
    if (f->tamanho == 0) {
        printf("(nenhum chamado pendente)\n");
        return;
    }

    int idx = f->inicio;

    for (int i = 0; i < f->tamanho; i++) {
        exibir_chamado(f->elementos[idx]);
        printf("------------------------\n");
        idx = (idx + 1) % f->capacidade;
    }
}

// Lê o chamados.csv e enfileira os chamados abertos, na ordem em que aparecem no arquivo
void carregar_chamados_abertos(Fila_Chamados* f) {
    FILE* arq = fopen("chamados.csv", "r");

    if (arq == NULL) {
        return; // sem arquivo, não há nada para carregar
    }

    Chamado* c;

    while ((c = ler_proximo_chamado(arq)) != NULL) {
        if (chamado_status(c) == 0) {
            if (!enfileirar_chamado(f, c)) {
                destruir_chamado(c); // a fila estava cheia e o chamado não coube: libera
            }
        } else {
            destruir_chamado(c); // não é pendente (em andamento ou concluído): não entra na fila
        }
    }

    fclose(arq);
}