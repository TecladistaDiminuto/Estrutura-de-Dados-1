#include <stdio.h>
#include <string.h>
#include "Menu.h"

// Leitura de dados

// Mostra a pergunta e lê uma linha de texto. Tira o Enter do final e troca por ";" por ","

static void ler_texto(const char* pergunta, char* destino, int tamanho){
    printf("%s", pergunta);

    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0'; // Se ocorrer um erro na leitura, define a string como vazia
        return;
    }

    if (strchr(destino, '\n') == NULL){
        int ch;
        while((ch = getchar()) != '\n' && ch != EOF) {
            // descarta o resto da linha
        }
    }

    destino[strcspn(destino, "\r\n")] = '\0';
    
    for (int i = 0; destino[i] != '\0'; i++){
        if (destino[i] == ';'){
            destino[i]=  ',';
        }
    }
    // Remove o '\n' do final
}

//mostra a pergunta e lê um número inteiro. Retorna -1 se o que foi digitado não for um número válido.
static int ler_inteiro(const char* pergunta){
    char linha[32];
    int numero;

    ler_texto(pergunta, linha, sizeof(linha));
    if (sscanf(linha, "%d", &numero) != 1) {
        return -1; // Retorna -1 se o que foi digitado não for um número válido
    }
    return numero; // Retorna o número lido
}

// ------- MENU PRINCIPAL -------

void executar_menu(Fila_Chamados* fila) {
    int opcao;

    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1 - Cadastro\n");
        printf("2 - Chamado\n");
        printf("0 - Sair\n");
    
        opcao = ler_inteiro("Escolha uma opção: ");

        switch (opcao) {
            case 1: {
                // Teste temporário: confere se os acentos digitados chegam corretamente
                // Função para adicionar chamado

                char teste[100];
                ler_texto("Digite um texto com acentos para teste: ", teste, sizeof(teste));
                printf("Você digitou: %s\n", teste);
                break;
            }

            case 2:
                // Função para listar chamados

                printf("(Chamado: em construção)\n");
                break;

            case 0:
                printf("Encerrando o sistema...\n");
                break;
            default:
                printf("Opção inválida! Tente novamente.\n");
        }
    } while (opcao != 0);
}