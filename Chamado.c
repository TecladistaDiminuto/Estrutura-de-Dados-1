#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Chamado.h"

// Aqui, e só aqui, fica a definição da struct (os campos)
struct Chamado {
    int id_chamado;
    int id_solicitante;
    int id_tecnico;      // 0 = nenhum técnico atribuído ainda
    char descricao[255];
    char resposta[255];
    int status;          // 0 - Aberto, 1 - Em andamento, 2 - Concluído
};

// ---------- CICLO DE VIDA ----------

// Abre o chamado com status 0 (aberto)
Chamado* abrir_chamado(int id, const Usuario* u, const char* descricao) {
    Chamado* c = (Chamado*) malloc(sizeof(Chamado));

    if (c == NULL) {
        printf("\n[ERRO] Falha ao alocar memoria para o chamado!\n");
        return NULL;
    }

    c->id_chamado = id;
    c->id_solicitante = usuario_id(u);
    c->id_tecnico = 0; // nenhum técnico atribuído ainda
    strncpy(c->descricao, descricao, sizeof(c->descricao) - 1);
    c->descricao[sizeof(c->descricao) - 1] = '\0'; // Garantir terminação nula
    c->resposta[0] = '\0'; // nenhuma resposta ainda
    c->status = 0;
    return c;
}

void destruir_chamado(Chamado* c) {
    free(c);
}

// Atribui um técnico ao chamado e muda o status para em andamento (1)
void atender_chamado(Chamado* c, const Tecnico* t) {
    c->id_tecnico = tecnico_id(t);
    c->status = 1;
}

// Finaliza o chamado com a solução dada pelo técnico e status concluído (2)
void fechar_chamado(Chamado* c, const char* resposta) {
    strncpy(c->resposta, resposta, sizeof(c->resposta) - 1);
    c->resposta[sizeof(c->resposta) - 1] = '\0';
    c->status = 2;
}

// Imprime a "ficha" formatada na tela. Os nomes são buscados nos arquivos a partir dos ids.
void exibir_chamado(const Chamado* c) {
    printf("ID do Chamado: %d\n", c->id_chamado);

    Usuario* u = buscar_usuario(c->id_solicitante);
    if (u != NULL) {
        printf("Solicitante: %s (Departamento: %s)\n", usuario_nome(u), usuario_departamento(u));
        destruir_usuario(u); // a busca devolveu uma cópia nova: precisa liberar
    } else {
        printf("Solicitante: (usuário %d não encontrado)\n", c->id_solicitante);
    }

    if (c->id_tecnico != 0) {
        Tecnico* t = buscar_tecnico(c->id_tecnico);
        if (t != NULL) {
            printf("Técnico Responsável: %s (Especialidade: %s)\n", tecnico_nome(t), tecnico_especialidade(t));
            destruir_tecnico(t);
        } else {
            printf("Técnico Responsável: (técnico %d não encontrado)\n", c->id_tecnico);
        }
    } else {
        printf("Técnico Responsável: Nenhum\n");
    }

    printf("Descrição: %s\n", c->descricao);
    printf("Resposta: %s\n", c->resposta);
    printf("Status: ");
    switch (c->status) {
        case 0:
            printf("Aberto\n");
            break;
        case 1:
            printf("Em andamento\n");
            break;
        case 2:
            printf("Concluído\n");
            break;
        default:
            printf("Desconhecido\n");
            break;
    }
}

// ---------- LEITURA DOS CAMPOS ----------

int chamado_id(const Chamado* c) {
    return c->id_chamado;
}

int chamado_status(const Chamado* c) {
    return c->status;
}

// ---------- ARQUIVO chamados.csv ----------

// Troca caracteres que quebrariam o CSV: ';' vira ',' e quebra de linha vira espaço
static void limpar_texto(char* destino, const char* origem, int tamanho) {
    strncpy(destino, origem, tamanho - 1);
    destino[tamanho - 1] = '\0';

    for (int i = 0; destino[i] != '\0'; i++) {
        if (destino[i] == ';') {
            destino[i] = ',';
        }
        if (destino[i] == '\n' || destino[i] == '\r') {
            destino[i] = ' ';
        }
    }
}

// Escreve um chamado como uma linha do CSV: id;id_usuario;id_tecnico;descricao;resposta;status
static void escrever_chamado(FILE* arq, const Chamado* c) {
    char descricao[255];
    char resposta[255];
    limpar_texto(descricao, c->descricao, sizeof(descricao));
    limpar_texto(resposta, c->resposta, sizeof(resposta));

    fprintf(arq, "%d;%d;%d;%s;%s;%d\n",
            c->id_chamado, c->id_solicitante, c->id_tecnico,
            descricao, resposta, c->status);
}

// Devolve o início do próximo campo e avança o cursor para depois do ';'.
// Diferente do strtok, funciona também com campos vazios.
static char* proximo_campo(char** cursor) {
    char* inicio = *cursor;
    char* separador = strchr(inicio, ';');

    if (separador != NULL) {
        *separador = '\0';        // fecha o campo no lugar do ';'
        *cursor = separador + 1;  // o próximo campo começa logo depois
    } else {
        *cursor = inicio + strlen(inicio); // era o último campo
    }
    return inicio;
}

// Converte uma linha do chamados.csv em um Chamado novo. Devolve NULL se a linha for inválida.
static Chamado* chamado_de_linha(char* linha) {
    char* cursor = linha;

    int id          = atoi(proximo_campo(&cursor));
    int id_usuario  = atoi(proximo_campo(&cursor));
    int id_tecnico  = atoi(proximo_campo(&cursor));
    char* descricao = proximo_campo(&cursor);
    char* resposta  = proximo_campo(&cursor);
    int status      = atoi(proximo_campo(&cursor));

    if (id <= 0) {
        return NULL; // linha em branco ou inválida
    }

    Chamado* c = (Chamado*) malloc(sizeof(Chamado));
    if (c == NULL) {
        return NULL;
    }

    c->id_chamado = id;
    c->id_solicitante = id_usuario;
    c->id_tecnico = id_tecnico;
    strncpy(c->descricao, descricao, sizeof(c->descricao) - 1);
    c->descricao[sizeof(c->descricao) - 1] = '\0';
    strncpy(c->resposta, resposta, sizeof(c->resposta) - 1);
    c->resposta[sizeof(c->resposta) - 1] = '\0';
    c->status = status;

    return c;
}

// Grava um chamado no final do arquivo chamados.csv
void salvar_chamado(const Chamado* c) {
    FILE* arq = fopen("chamados.csv", "a");

    if (arq == NULL) {
        printf("\n[ERRO] Nao foi possivel abrir chamados.csv para escrita!\n");
        return;
    }

    escrever_chamado(arq, c);
    fclose(arq);
}

// Atualiza o chamado no chamados.csv (troca a linha do mesmo id). Se o id ainda não existir, adiciona no final.
void atualizar_chamado(const Chamado* c) {
    FILE* original = fopen("chamados.csv", "r");

    if (original == NULL) {
        salvar_chamado(c); // o arquivo ainda não existe: é o primeiro chamado
        return;
    }

    FILE* temp = fopen("chamados.tmp", "w");

    if (temp == NULL) {
        printf("\n[ERRO] Nao foi possivel criar o arquivo temporario!\n");
        fclose(original);
        return;
    }

    char linha[600];
    int encontrou = 0;

    while (fgets(linha, sizeof(linha), original) != NULL) {
        if (atoi(linha) == c->id_chamado) { // atoi lê só o número do começo da linha: o id
            if (!encontrou) {
                escrever_chamado(temp, c);  // troca a linha antiga pela nova
                encontrou = 1;
            }
            // se o mesmo id aparecer de novo, essas linhas repetidas são descartadas
        } else {
            fputs(linha, temp);             // copia a linha como estava
        }
    }

    if (!encontrou) {
        escrever_chamado(temp, c);          // chamado novo: vai para o final
    }

    fclose(original);
    fclose(temp);

    remove("chamados.csv");                 // apaga o arquivo antigo
    rename("chamados.tmp", "chamados.csv"); // o temporário assume o lugar dele
}

// Lê o próximo chamado válido de um arquivo já aberto. Devolve um chamado novo (quem chamou deve destruir) ou NULL quando o arquivo acaba.
Chamado* ler_proximo_chamado(FILE* arq) {
    char linha[600];

    while (fgets(linha, sizeof(linha), arq) != NULL) {
        Chamado* c = chamado_de_linha(linha);

        if (c != NULL) {
            return c;
        }
        // linha inválida: pula para a próxima
    }
    return NULL;
}

// Procura um chamado pelo id no chamados.csv. Devolve um chamado novo ou NULL se não achar.
Chamado* buscar_chamado(int id) {
    FILE* arq = fopen("chamados.csv", "r");

    if (arq == NULL) {
        return NULL;
    }

    Chamado* c;

    while ((c = ler_proximo_chamado(arq)) != NULL) {
        if (c->id_chamado == id) {
            fclose(arq);
            return c;
        }
        destruir_chamado(c); // não era este: libera e lê o próximo
    }

    fclose(arq);
    return NULL;
}

// Descobre o próximo id livre: o maior id do arquivo + 1
int proximo_id_chamado(void) {
    FILE* arq = fopen("chamados.csv", "r");

    if (arq == NULL) {
        return 1; // arquivo ainda não existe: o primeiro chamado é o 1
    }

    char linha[600];
    int maior = 0;

    while (fgets(linha, sizeof(linha), arq) != NULL) {
        int id = atoi(linha); // o id é o número no começo da linha
        if (id > maior) {
            maior = id;
        }
    }

    fclose(arq);
    return maior + 1;
}