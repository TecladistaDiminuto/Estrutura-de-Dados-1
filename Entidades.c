#include <stdio.h>
#include <string.h>
#include "Entidades.h"

// Função para preencher os dados do usuário
Usuario criar_usuario(int id, const char* nome, const char* departamento) {
    Usuario u;
    u.id = id;
    strncpy(u.nome, nome, sizeof(u.nome) - 1);
    u.nome[sizeof(u.nome) - 1] = '\0'; // Garantir terminação nula
    strncpy(u.departamento, departamento, sizeof(u.departamento) - 1);
    u.departamento[sizeof(u.departamento) - 1] = '\0'; // Garantir terminação nula
    return u;
}

//Função para preencher os dados do técnico
Tecnico criar_tecnico(int id, const char* nome, const char* especialidade) {
    Tecnico t;
    t.id = id;
    strncpy(t.nome, nome, sizeof(t.nome) - 1);
    t.nome[sizeof(t.nome) - 1] = '\0'; // Garantir terminação nula
    strncpy(t.especialidade, especialidade, sizeof(t.especialidade) - 1);
    t.especialidade[sizeof(t.especialidade) - 1] = '\0'; // Garantir terminação nula
    return t;
}

// Grava um usuário no final do arquivo usuarios.csv, se o id ainda não existir
void salvar_usuario (const Usuario* u){
    
    Usuario existente;

    if(buscar_usuario(u->id,&existente)){ // já tem alguém com esse id no arquivo?
        printf("\n[AVISO] Já existe um usuário com ID %d no arquivo usuarios.csv. Nada foi gravado.\n", u->id);
        return;
    }

    FILE* arq = fopen("usuarios.csv","a"); // "a" = "append": escreve no final e cria o arquivo se não existir

    if (arq == NULL) {
        printf("\n [ERRO] Não foi possivel abrir o arquivo usuarios.csv para escrita!\n");
        return;
    }

    fprintf(arq, "%d;%s;%s\n", u->id, u->nome, u->departamento);
    fclose(arq); // fecha o arquivo (é aqui que os dados ficam realmente gravados no disco)
}

int buscar_usuario(int id, Usuario* destino){
    FILE* arq = fopen("usuarios.csv", "r"); // "r" = "read": abre o arquivo para leitura

    if (arq == NULL) {
        return 0; // o arquivo ainda não existe: nenhum usuário foi cadastrado.
    }

    char linha[256];

    while (fgets(linha, sizeof(linha), arq) != NULL){ // lê uma linha por vez, até acabar o arquivo
        Usuario u;

        //separa a linha em: número; texto até o próximo ; ; texto até o fim da linha
        if (sscanf(linha, "%d;%99[^;];%99[^\n]", &u.id, u.nome, u.departamento) == 3) {
            if (u.id == id) {
                *destino = u; // copia o usuário encontrado para quem chamou a função
                fclose(arq);
                return 1; // usuário encontrado
            }
        }
    }
    fclose(arq);
    return 0; // usuário não encontrado
}

// Grava um usuário no final do arquivo usuarios.csv, se o id ainda não existir
void salvar_tecnico (const Tecnico* t){
    
    Tecnico existente;

    if(buscar_tecnico(t->id,&existente)){ // já tem alguém com esse id no arquivo?
        printf("\n[AVISO] Já existe um técnico com ID %d no arquivo tecnicos.csv. Nada foi gravado.\n", t->id);
        return;
    }

    FILE* arq = fopen("tecnicos.csv","a"); // "a" = "append": escreve no final e cria o arquivo se não existir

    if (arq == NULL) {
        printf("\n [ERRO] Não foi possivel abrir o arquivo tecnicos.csv para escrita!\n");
        return;
    }

    fprintf(arq, "%d;%s;%s\n", t->id, t->nome, t->especialidade);
    fclose(arq); // fecha o arquivo (é aqui que os dados ficam realmente gravados no disco)
}

int buscar_tecnico(int id, Tecnico* destino){
    FILE* arq = fopen("tecnicos.csv", "r"); // "r" = "read": abre o arquivo para leitura

    if (arq == NULL) {
        return 0; // o arquivo ainda não existe: nenhum técnico foi cadastrado.
    }

    char linha[256];

    while (fgets(linha, sizeof(linha), arq) != NULL){ // lê uma linha por vez, até acabar o arquivo
        Tecnico t;

        //separa a linha em: número; texto até o próximo ; ; texto até o fim da linha
        if (sscanf(linha, "%d;%99[^;];%99[^\n]", &t.id, t.nome, t.especialidade) == 3) {
            if (t.id == id) {
                *destino = t; // copia o técnico encontrado para quem chamou a função
                fclose(arq);
                return 1; // técnico encontrado
            }
        }
    }
    fclose(arq);
    return 0; // técnico não encontrado
}