#ifndef ENTIDADES_H
   
    #define ENTIDADES_H

    typedef struct {
        int id;
        char nome[100];
        char departamento[100];
    } Usuario; // Caracracterísticas do Usuário

    Usuario criar_usuario (int id, const char* nome, const char* departamento); //assinatura das funções (como cabeçalho das Subs/Functions no VBA)
    void salvar_usuario(const Usuario* u); // grava o usuário no final do arquivo.csv
    int buscar_usuario(int id, Usuario* destino); // procura o usuário no usuarios.csv; retorna 1 se achou, 0 se não achou; se achou, copia os dados para destino

    typedef struct {
        int id;
        char nome[100];
        char especialidade[255];
    } Tecnico; // Características do Técnico

    Tecnico criar_tecnico (int id, const char* nome, const char* especialidade); //Assinatura das funções (como cabeçalho das Subs/Functions no VBA)
    void salvar_tecnico(const Tecnico* t); // grava o técnico no final do arquivo.csv
    int buscar_tecnico(int id, Tecnico* destino); // procura o técnico no tecnicos.csv; retorna 1 se achou, 0 se não achou; se achou, copia os dados para destino

#endif // ENTIDADES_H
