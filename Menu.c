#include <stdio.h>
#include <string.h>
#include "Menu.h"

// ---------- LEITURA DE DADOS ----------

// Mostra a pergunta e lê uma linha de texto. Tira o Enter do final e troca ';' por ',' (o ';' é o separador do CSV)
static void ler_texto(const char* pergunta, char* destino, int tamanho) {
    printf("%s", pergunta);

    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }

    if (strchr(destino, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { } // descarta o excesso, se digitou além do limite
    }

    destino[strcspn(destino, "\r\n")] = '\0'; // apaga o Enter do final

    for (int i = 0; destino[i] != '\0'; i++) {
        if (destino[i] == ';') {
            destino[i] = ',';
        }
    }
}

// Mostra a pergunta e lê um número inteiro. Retorna -1 se o que foi digitado não for um número
static int ler_inteiro(const char* pergunta) {
    char linha[32];
    int numero;

    ler_texto(pergunta, linha, sizeof(linha));

    if (sscanf(linha, "%d", &numero) != 1) {
        return -1;
    }
    return numero;
}

// ---------- CADASTRO ----------

static void cadastrar_usuario(void) {
    char nome[100];
    char departamento[100];

    printf("\n--- NOVO USUÁRIO ---\n");

    int id = ler_inteiro("ID do usuário: ");
    if (id <= 0) {
        printf("[ERRO] ID inválido: digite um número maior que zero.\n");
        return;
    }

    Usuario* existente = buscar_usuario(id);
    if (existente != NULL) {
        printf("[AVISO] Já existe um usuário com o ID %d (%s).\n", id, usuario_nome(existente));
        destruir_usuario(existente); // a busca devolveu uma cópia nova: precisa liberar
        return;
    }

    ler_texto("Nome: ", nome, sizeof(nome));
    ler_texto("Departamento: ", departamento, sizeof(departamento));

    if (nome[0] == '\0' || departamento[0] == '\0') {
        printf("[ERRO] O nome e o departamento não podem ficar vazios.\n");
        return;
    }

    Usuario* u = criar_usuario(id, nome, departamento);
    if (u == NULL) {
        return; // o criar_usuario já mostrou o erro de memória
    }

    salvar_usuario(u);
    destruir_usuario(u); // já está gravado no arquivo: a cópia em memória não é mais necessária
    printf("Usuário cadastrado com sucesso!\n");
}

static void cadastrar_tecnico(void) {
    char nome[100];
    char especialidade[255];

    printf("\n--- NOVO TÉCNICO ---\n");

    int id = ler_inteiro("ID do técnico: ");
    if (id <= 0) {
        printf("[ERRO] ID inválido: digite um número maior que zero.\n");
        return;
    }

    Tecnico* existente = buscar_tecnico(id);
    if (existente != NULL) {
        printf("[AVISO] Já existe um técnico com o ID %d (%s).\n", id, tecnico_nome(existente));
        destruir_tecnico(existente);
        return;
    }

    ler_texto("Nome: ", nome, sizeof(nome));
    ler_texto("Especialidade: ", especialidade, sizeof(especialidade));

    if (nome[0] == '\0' || especialidade[0] == '\0') {
        printf("[ERRO] O nome e a especialidade não podem ficar vazios.\n");
        return;
    }

    Tecnico* t = criar_tecnico(id, nome, especialidade);
    if (t == NULL) {
        return;
    }

    salvar_tecnico(t);
    destruir_tecnico(t);
    printf("Técnico cadastrado com sucesso!\n");
}

static void menu_cadastro(void) {
    int opcao;

    do {
        printf("\n=== CADASTRO ===\n");
        printf("1 - Usuário\n");
        printf("2 - Técnico\n");
        printf("0 - Voltar\n");
        opcao = ler_inteiro("Escolha: ");

        switch (opcao) {
            case 1: cadastrar_usuario(); break;
            case 2: cadastrar_tecnico(); break;
            case 0: break;
            default: printf("Opção inválida.\n");
        }
    } while (opcao != 0);
}

// ---------- CHAMADOS ----------

static void iniciar_chamado(Fila_Chamados* fila) {
    char descricao[255];

    printf("\n--- NOVO CHAMADO ---\n");

    if (fila_cheia(fila)) {
        printf("[AVISO] A fila de chamados está cheia. Atenda algum chamado antes de abrir outro.\n");
        return;
    }

    int id_usuario = ler_inteiro("ID do solicitante: ");
    Usuario* u = buscar_usuario(id_usuario);
    if (u == NULL) {
        printf("[ERRO] Usuário não encontrado. Cadastre-o primeiro no menu Cadastro.\n");
        return;
    }

    printf("Solicitante: %s (%s)\n", usuario_nome(u), usuario_departamento(u));
    ler_texto("Descrição do problema: ", descricao, sizeof(descricao));

    if (descricao[0] == '\0') {
        printf("[ERRO] A descrição não pode ficar vazia.\n");
        destruir_usuario(u); // saída antecipada: não esqueça de liberar o usuário
        return;
    }

    Chamado* c = abrir_chamado(proximo_id_chamado(), u, descricao); // o id é gerado a partir do arquivo
    destruir_usuario(u); // o chamado só guardou o id do usuário: a cópia não é mais necessária

    if (c == NULL) {
        return; // o abrir_chamado já mostrou o erro de memória
    }

    atualizar_chamado(c); // grava no chamados.csv ANTES de enfileirar
    int id_chamado = chamado_id(c);

    if (!enfileirar_chamado(fila, c)) {
        destruir_chamado(c); // não coube na fila: o chamado continua sendo nosso
        return;
    }
    // se entrou, a fila é a dona do chamado e nós não mexemos mais nele

    printf("Chamado %d aberto com sucesso!\n", id_chamado);
}

// Atende e conclui o primeiro chamado da fila (a fila não pode estar vazia)
static void atender_proximo(Fila_Chamados* fila) {
    char resposta[255];

    int id_tecnico = ler_inteiro("ID do técnico que vai atender: ");
    Tecnico* t = buscar_tecnico(id_tecnico);
    if (t == NULL) {
        printf("[ERRO] Técnico não encontrado. Cadastre-o primeiro no menu Cadastro.\n");
        return;
    }

    ler_texto("Solução dada ao chamado: ", resposta, sizeof(resposta));

    // só chega aqui com tudo validado, então o chamado não se perde
    Chamado* c = desenfileirar_chamado(fila);
    if (c == NULL) {
        destruir_tecnico(t);
        return;
    }

    atender_chamado(c, t);
    destruir_tecnico(t); // o chamado só guardou o id do técnico
    fechar_chamado(c, resposta);
    atualizar_chamado(c);

    printf("\nChamado concluído:\n");
    exibir_chamado(c);

    destruir_chamado(c); // saiu da fila: o dono agora é esta função, que já terminou de usar
}

static void chamados_pendentes(Fila_Chamados* fila) {
    printf("\n--- CHAMADOS PENDENTES ---\n");
    listar_chamados(fila);

    if (fila_vazia(fila)) {
        return;
    }

    if (ler_inteiro("\nAtender o próximo da fila? (1 = sim, 0 = não): ") == 1) {
        atender_proximo(fila);
    }
}

static void chamados_finalizados(void) {
    printf("\n--- CHAMADOS FINALIZADOS ---\n");

    FILE* arq = fopen("chamados.csv", "r");
    if (arq == NULL) {
        printf("(nenhum chamado finalizado)\n");
        return;
    }

    Chamado* c;
    int total = 0;

    while ((c = ler_proximo_chamado(arq)) != NULL) {
        if (chamado_status(c) == 2) {
            exibir_chamado(c);
            printf("------------------------\n");
            total++;
        }
        destruir_chamado(c); // cada chamado lido é uma cópia nova: sempre libera
    }

    fclose(arq);

    if (total == 0) {
        printf("(nenhum chamado finalizado)\n");
    }
}

static void menu_chamado(Fila_Chamados* fila) {
    int opcao;

    do {
        printf("\n=== CHAMADO ===\n");
        printf("1 - Iniciar um chamado\n");
        printf("2 - Chamados pendentes\n");
        printf("3 - Chamados finalizados\n");
        printf("0 - Voltar\n");
        opcao = ler_inteiro("Escolha: ");

        switch (opcao) {
            case 1: iniciar_chamado(fila); break;
            case 2: chamados_pendentes(fila); break;
            case 3: chamados_finalizados(); break;
            case 0: break;
            default: printf("Opção inválida.\n");
        }
    } while (opcao != 0);
}

// ---------- MENU PRINCIPAL ----------

void executar_menu(Fila_Chamados* fila) {
    int opcao;

    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1 - Cadastro\n");
        printf("2 - Chamado\n");
        printf("0 - Sair\n");

        opcao = ler_inteiro("Escolha uma opção: ");

        switch (opcao) {
            case 1:
                menu_cadastro();
                break;
            case 2:
                menu_chamado(fila);
                break;
            case 0:
                printf("Encerrando o sistema...\n");
                break;
            default:
                printf("Opção inválida! Tente novamente.\n");
        }
    } while (opcao != 0);
}