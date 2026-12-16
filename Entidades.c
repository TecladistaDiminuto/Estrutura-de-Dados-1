#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Entidades.h"

// Aqui, e só aqui, ficam as definições das structs (os campos)
struct Usuario {
    int id;
    char nome[100];
    char departamento[100];
};

struct Tecnico {
    int id;
    char nome[100];
    char especialidade[255];
};

// ---------- USUARIO ----------

Usuario* criar_usuario(int id, const char* nome, const char* departamento) {
    Usuario* u = (Usuario*) malloc(sizeof(Usuario));

    if (u == NULL) {
        printf("\n[ERRO] Falha ao alocar memoria para o usuario!\n");
        return NULL;
    }

    u->id = id;
    strncpy(u->nome, nome, sizeof(u->nome) - 1);
    u->nome[sizeof(u->nome) - 1] = '\0'; // Garantir terminação nula
    strncpy(u->departamento, departamento, sizeof(u->departamento) - 1);
    u->departamento[sizeof(u->departamento) - 1] = '\0';
    return u;
}

void destruir_usuario(Usuario* u) {
    free(u); // free(NULL) é permitido e não faz nada
}

int usuario_id(const Usuario* u) {
    return u->id;
}

const char* usuario_nome(const Usuario* u) {
    return u->nome;
}

const char* usuario_departamento(const Usuario* u) {
    return u->departamento;
}

// Grava um usuário no final do arquivo usuarios.csv, se o id ainda não existir
void salvar_usuario(const Usuario* u) {
    Usuario* existente = buscar_usuario(u->id);

    if (existente != NULL) {
        printf("\n[AVISO] Já existe um usuário com ID %d no arquivo usuarios.csv. Nada foi gravado.\n", u->id);
        destruir_usuario(existente); // a busca devolveu uma cópia nova: precisa liberar
        return;
    }

    FILE* arq = fopen("usuarios.csv", "a");

    if (arq == NULL) {
        printf("\n[ERRO] Nao foi possivel abrir usuarios.csv para escrita!\n");
        return;
    }

    fprintf(arq, "%d;%s;%s\n", u->id, u->nome, u->departamento);
    fclose(arq);
}

// Procura um usuário pelo id no usuarios.csv. Devolve uma cópia nova ou NULL se não achar
Usuario* buscar_usuario(int id) {
    FILE* arq = fopen("usuarios.csv", "r");

    if (arq == NULL) {
        return NULL; // o arquivo ainda não existe: nenhum usuário cadastrado
    }

    char linha[256];

    while (fgets(linha, sizeof(linha), arq) != NULL) {
        int id_lido;
        char nome[100];
        char departamento[100];

        if (sscanf(linha, "%d;%99[^;];%99[^\n]", &id_lido, nome, departamento) == 3) {
            if (id_lido == id) {
                fclose(arq);
                return criar_usuario(id_lido, nome, departamento);
            }
        }
    }

    fclose(arq);
    return NULL;
}

// ---------- TECNICO ----------

Tecnico* criar_tecnico(int id, const char* nome, const char* especialidade) {
    Tecnico* t = (Tecnico*) malloc(sizeof(Tecnico));

    if (t == NULL) {
        printf("\n[ERRO] Falha ao alocar memoria para o tecnico!\n");
        return NULL;
    }

    t->id = id;
    strncpy(t->nome, nome, sizeof(t->nome) - 1);
    t->nome[sizeof(t->nome) - 1] = '\0';
    strncpy(t->especialidade, especialidade, sizeof(t->especialidade) - 1);
    t->especialidade[sizeof(t->especialidade) - 1] = '\0';
    return t;
}

void destruir_tecnico(Tecnico* t) {
    free(t);
}

int tecnico_id(const Tecnico* t) {
    return t->id;
}

const char* tecnico_nome(const Tecnico* t) {
    return t->nome;
}

const char* tecnico_especialidade(const Tecnico* t) {
    return t->especialidade;
}

// Grava um técnico no final do arquivo tecnicos.csv, se o id ainda não existir
void salvar_tecnico(const Tecnico* t) {
    Tecnico* existente = buscar_tecnico(t->id);

    if (existente != NULL) {
        printf("\n[AVISO] Já existe um técnico com ID %d no arquivo tecnicos.csv. Nada foi gravado.\n", t->id);
        destruir_tecnico(existente);
        return;
    }

    FILE* arq = fopen("tecnicos.csv", "a");

    if (arq == NULL) {
        printf("\n[ERRO] Nao foi possivel abrir tecnicos.csv para escrita!\n");
        return;
    }

    fprintf(arq, "%d;%s;%s\n", t->id, t->nome, t->especialidade);
    fclose(arq);
}

// Procura um técnico pelo id no tecnicos.csv. Devolve uma cópia nova ou NULL se não achar
Tecnico* buscar_tecnico(int id) {
    FILE* arq = fopen("tecnicos.csv", "r");

    if (arq == NULL) {
        return NULL;
    }

    char linha[512];

    while (fgets(linha, sizeof(linha), arq) != NULL) {
        int id_lido;
        char nome[100];
        char especialidade[255];

        if (sscanf(linha, "%d;%99[^;];%254[^\n]", &id_lido, nome, especialidade) == 3) {
            if (id_lido == id) {
                fclose(arq);
                return criar_tecnico(id_lido, nome, especialidade);
            }
        }
    }

    fclose(arq);
    return NULL;
}