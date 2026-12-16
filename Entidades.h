#ifndef ENTIDADES_H

    #define ENTIDADES_H

    // Tipos "opacos": o .h só diz que eles existem. Os campos ficam escondidos dentro do Entidades.c
    typedef struct Usuario Usuario;
    typedef struct Tecnico Tecnico;

    // ---------- Usuario ----------
    Usuario* criar_usuario(int id, const char* nome, const char* departamento); // aloca e preenche; devolve NULL se faltar memória
    void destruir_usuario(Usuario* u);                                          // libera a memória do usuário

    int usuario_id(const Usuario* u);
    const char* usuario_nome(const Usuario* u);
    const char* usuario_departamento(const Usuario* u);

    void salvar_usuario(const Usuario* u); // grava no usuarios.csv, se o id ainda não existir
    Usuario* buscar_usuario(int id);       // procura no usuarios.csv; devolve um usuário novo (quem chamou deve destruir) ou NULL

    // ---------- Tecnico ----------
    Tecnico* criar_tecnico(int id, const char* nome, const char* especialidade);
    void destruir_tecnico(Tecnico* t);

    int tecnico_id(const Tecnico* t);
    const char* tecnico_nome(const Tecnico* t);
    const char* tecnico_especialidade(const Tecnico* t);

    void salvar_tecnico(const Tecnico* t);
    Tecnico* buscar_tecnico(int id);

#endif // ENTIDADES_H