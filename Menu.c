#include <stdio.h>
#include <string.h>
#include "Menu.h"

// Leitura de dados

// Mostra a pergunta e lê uma linha de texto. Tira o Enter do final e troca por ";" por ","

static void ler_texto(const char *pergunta, char *destino, int tamanho)
{
    printf("%s", pergunta);

    if (fgets(destino, tamanho, stdin) == NULL)
    {
        destino[0] = '\0'; // Se ocorrer um erro na leitura, define a string como vazia
        return;
    }

    if (strchr(destino, '\n') == NULL)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            // descarta o resto da linha
        }
    }

    destino[strcspn(destino, "\r\n")] = '\0';

    for (int i = 0; destino[i] != '\0'; i++)
    {
        if (destino[i] == ';')
        {
            destino[i] = ',';
        }
    }
    // Remove o '\n' do final
}

// mostra a pergunta e lê um número inteiro. Retorna -1 se o que foi digitado não for um número válido.
static int ler_inteiro(const char *pergunta)
{
    char linha[32];
    int numero;

    ler_texto(pergunta, linha, sizeof(linha));
    if (sscanf(linha, "%d", &numero) != 1)
    {
        return -1; // Retorna -1 se o que foi digitado não for um número válido
    }
    return numero; // Retorna o número lido
}

// ------ CADASTRO ----------
static void cadastrar_usuario(void)
{
    Usuario existente;
    char nome[100];
    char departamento[100];

    printf("\n --- NOVO USUÁRIO ---\n");

    int id = ler_inteiro("ID do usuário: ");
    if (id <= 0)
    {
        printf("[ERRO] ID inválido. digite um número maior que zero.\n");
        return;
    }

    if (buscar_usuario(id, &existente))
    {
        printf("[AVISO] Já existe um usuário com o ID %d (%s).\n", id, existente.nome);
        return;
    }

    ler_texto("Nome: ", nome, sizeof(nome));
    ler_texto("Departamento: ", departamento, sizeof(departamento));

    if (nome[0] == '\0')
    {
        printf("[ERRO] O nome não pode ficar vazio.\n");
        return;
    }

    Usuario u = criar_usuario(id, nome, departamento);
    salvar_usuario(&u);
    printf("[SUCESSO] Usuário %s cadastrado com sucesso!\n", u.nome);
}

static void cadastrar_tecnico(void)
{
    // Função para cadastrar técnico (em construção)
    Tecnico existente;
    char nome[100];
    char especialidade[255];

    printf("\n ---  novo técnico ---\n");

    int id = ler_inteiro("ID do técnico: ");
    if (id <= 0)
    {
        printf("[ERRO] ID inválido: digite um número mario que zero.\n");
        return;
    }

    if (buscar_tecnico(id, &existente))
    {

        printf("[AVISO] Já existe um técnico com o ID %d (%s).\n", id, existente.nome);
        return;
    }

    ler_texto("Nome: ", nome, sizeof(nome));
    ler_texto("Especialidade: ", especialidade, sizeof(especialidade));

    if (nome[0] == '\0')
    {
        printf("[ERRO] O nome não pode ficar vazio.\n");
        return;
    }

    Tecnico t = criar_tecnico(id, nome, especialidade);
    salvar_tecnico(&t);
    printf("Técnico cadastrado com sucesso!\n");
}

static void menu_cadastro(void)
{
    int opcao;

    do
    {
        printf("\n=== Cadastro === \n");
        printf("1 - Usuário\n");
        printf("2 - Técnico\n");
        printf("0 - Voltar\n");

        opcao = ler_inteiro("Escolha: ");

        switch (opcao)
        {

        case 1:
            cadastrar_usuario();
            break;
        case 2:
            cadastrar_tecnico();
            break;
        case 0:
            break;
        default:
            printf("Opção inválida.\n");
        }

    } while (opcao != 0);
}

// ------- MENU PRINCIPAL -------

void executar_menu(Fila_Chamados *fila)
{
    int opcao;

    do
    {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1 - Cadastro\n");
        printf("2 - Chamado\n");
        printf("0 - Sair\n");

        opcao = ler_inteiro("Escolha uma opção: ");

        switch (opcao)
        {
        case 1:
        {
            menu_cadastro();
            break;
        }

        case 2:
        {
            // Função para listar chamados

            printf("(Chamado: em construção)\n");
            break;
        }

        case 0:
        {
            printf("Encerrando o sistema...\n");
            break;
        }
        default:
            printf("Opção inválida! Tente novamente.\n");
        }
    } while (opcao != 0);
}