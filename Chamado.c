#include <stdio.h>
#include <string.h>
#include "Chamado.h"
#include <stdlib.h>

// Abre o chamado com status 0 (pendente)
Chamado abrir_chamado(int id, Usuario u, const char* descricao) {
    Chamado c;
    c.id_chamado = id;
    c.solicitante = u;
    c.tecnico_responsavel.id = 0; // Nenhum técnico atribuído ainda
    strncpy(c.descricao, descricao, sizeof(c.descricao) - 1);
    c.descricao[sizeof(c.descricao) - 1] = '\0'; // Garantir terminação nula
    c.resposta[0] = '\0'; // Nenhuma resposta ainda
    c.status = 0; // Chamado aberto
    return c;
}

// Atribui um técnico ao chamado e muda o status para em andamento (1)
void atender_chamado(Chamado* c, Tecnico t) {
    c->tecnico_responsavel = t;
    c->status = 1; // Em andamento
}

//Finaliza o chamado com a solução dada pelo técnico e status concluído (2)
void fechar_chamado(Chamado* c, const char* resposta) {
    strncpy (c->resposta, resposta, sizeof(c->resposta) - 1);
    c->resposta[sizeof(c->resposta) - 1] = '\0'; // Garantir terminação nula
    c->status = 2; // 2 = Concluído
}

// Imprime a "ficha" formatada na tela
void exibir_chamado(const Chamado* c) {
    printf("ID do Chamado: %d\n", c->id_chamado);
    printf("Solicitante: %s (Departamento: %s)\n", c->solicitante.nome, c->solicitante.departamento);
    if (c->tecnico_responsavel.id != 0) {
        printf("Técnico Responsável: %s (Especialidade: %s)\n", c->tecnico_responsavel.nome, c->tecnico_responsavel.especialidade);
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

//Troca caracteres que quebrariam o CSV: ";" vira "," e quebra de linha vira espaço
static void limpar_texto(char* destino, const char* origem, int tamanho) {
    strncpy(destino, origem, tamanho - 1);
    destino[tamanho - 1] = '\0'; // Garantir terminação nula

    for (int i = 0;destino[i] != '\0';i++){
        if (destino[i] == ';') {
            destino[i] = ','; // Substitui ";" por ","
        } 
        
        if (destino[i] == '\n' || destino[i] == '\r') {
            destino[i] = ' '; // Substitui quebras de linha por espaço
        }
    }
}

// escreve um chamado como uma linha do CSV (usado ao salvar e ao atualizar)
static void escrever_chamado(FILE* arq, const Chamado* c) {
    char descricao[255];
    char resposta[255];

    limpar_texto(descricao, c->descricao, sizeof(descricao));
    limpar_texto(resposta, c->resposta, sizeof(resposta));

    fprintf(arq, "%d;%d;%d;%s;%s;%d\n", c->id_chamado, c->solicitante.id, c->tecnico_responsavel.id, descricao, resposta, c->status);
}

// Grava um chamado no final do arquivo chamados.csv
void salvar_chamado(const Chamado* c){
    FILE* arq = fopen("chamados.csv","a"); // "a" = "append": escreve no final e cria o arquivo se não existir

    if (arq == NULL) {
        printf("\n [ERRO] Não foi possivel abrir o arquivo chamados.csv para escrita!\n");
        return;
    }

    escrever_chamado(arq, c);
    fclose(arq); // fecha o arquivo (é aqui que os dados ficam realmente gravados no disco)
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

// Converte uma linha do chamados.csv em um Chamado. Retorna 1 se deu certo, 0 se a linha for inválida.
static int chamado_de_linha(char* linha, Chamado* c) {
    char* cursor = linha;

    int id         = atoi(proximo_campo(&cursor));
    int id_usuario = atoi(proximo_campo(&cursor));
    int id_tecnico = atoi(proximo_campo(&cursor));
    char* descricao = proximo_campo(&cursor);
    char* resposta  = proximo_campo(&cursor);
    int status     = atoi(proximo_campo(&cursor));

    Usuario u;
    if (!buscar_usuario(id_usuario, &u)) {
        return 0; // usuário não existe no usuarios.csv
    }

    c->id_chamado = id;
    c->solicitante = u;

    if (id_tecnico != 0) {
        if (!buscar_tecnico(id_tecnico, &c->tecnico_responsavel)) {
            return 0; // técnico não existe no tecnicos.csv
        }
    } else {
        c->tecnico_responsavel = (Tecnico){0}; // nenhum técnico atribuído
    }

    strncpy(c->descricao, descricao, sizeof(c->descricao) - 1);
    c->descricao[sizeof(c->descricao) - 1] = '\0';
    strncpy(c->resposta, resposta, sizeof(c->resposta) - 1);
    c->resposta[sizeof(c->resposta) - 1] = '\0';
    c->status = status;

    return 1;
}

// Procura um chamado pelo id no arquivo chamados.csv
int buscar_chamado(int id, Chamado* destino) {
    FILE* arq = fopen("chamados.csv", "r");

    if (arq == NULL) {
        return 0;
    }

    char linha[600];

    while (fgets(linha, sizeof(linha), arq) != NULL) {
        Chamado c;

        if (chamado_de_linha(linha, &c) && c.id_chamado == id) {
            *destino = c;
            fclose(arq);
            return 1;
        }
    }

    fclose(arq);
    return 0;
}

void atualizar_chamado (const Chamado* c){
    FILE* original = fopen("chamados.csv", "r");

    if (original == NULL) {
        salvar_chamado(c);
        return;
    }
    
    FILE* temp=fopen("chamados.tmp","w"); //write: cria o arquivo se não existir, e apaga o conteúdo se existir

    if(temp==NULL){
        printf("\n[ERRO] Não foi possível criar o arquivo temporário para atualizar o chamado.\n");
        fclose(original);
        return;
    }

    char linha[600];
    int encontrou=0;

    while(fgets(linha,sizeof(linha),original)!=NULL){
        if (atoi(linha)==c->id_chamado){// atoi lê só o número do começo da linha: o id
            if (!encontrou){
                escrever_chamado(temp,c);
                encontrou = 1;
            }

            // se o mesmo id aparecer de novo, essas linhas repetidas são descartadas

        }else{
            fputs(linha, temp); //copia a linha como estava
        }
    }

    if (!encontrou) {
        escrever_chamado(temp, c); // chamado novo: vai para o final
    }

    fclose(original);
    fclose(temp);

    remove("chamados.csv");                 // apaga o arquivo antigo
    rename("chamados.tmp", "chamados.csv"); // o temporário assume o lugar dele
}

// Lê o próximo chamado válido de um arquivo já aberto. Retorna 1 se leu, 0 se o arquivo acabou.
int ler_proximo_chamado(FILE* arq, Chamado* c) {
    char linha[600];

    while (fgets(linha, sizeof(linha), arq) != NULL) {
        if (chamado_de_linha(linha, c)) {
            return 1; // leu um chamado válido
        }
        // linha inválida (usuário ou técnico inexistente): pula para a próxima
    }
    return 0; // acabou o arquivo
}

//Descobre o próximo id livre: o maior id do arquivo + 1
int proximo_id_chamado(void) {
    FILE* arq = fopen("chamados.csv", "r");

    if (arq == NULL) {
        return 1; // arquivo não existe, então o próximo id é 1
    }

    char linha[600];
    int maior=0;
    

    while (fgets(linha, sizeof(linha), arq) != NULL) {
        
        int id= atoi(linha); // id é o número no começo da linha, antes do primeiro ';'
        
        if(id>maior){
            maior=id;
        }
        
    }

    fclose(arq);
    return maior + 1; // próximo id é o maior encontrado + 1
}