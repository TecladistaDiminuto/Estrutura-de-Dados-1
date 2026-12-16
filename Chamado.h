#ifndef CHAMADO_H

    #define CHAMADO_H

    #include <stdio.h>
    #include "Entidades.h"

    // Tipo "opaco": os campos ficam escondidos dentro do Chamado.c
    typedef struct Chamado Chamado;

    // ---------- Ciclo de vida ----------
    Chamado* abrir_chamado(int id, const Usuario* u, const char* descricao); // cria com status 0 (aberto); NULL se faltar memória
    void destruir_chamado(Chamado* c);                                       // libera a memória do chamado

    void atender_chamado(Chamado* c, const Tecnico* t); // atribui o técnico e muda o status para 1 (em andamento)
    void fechar_chamado(Chamado* c, const char* resposta); // grava a resposta e muda o status para 2 (concluído)
    void exibir_chamado(const Chamado* c);                 // mostra a ficha do chamado na tela

    // ---------- Leitura dos campos ----------
    int chamado_id(const Chamado* c);
    int chamado_status(const Chamado* c); // 0 - Aberto, 1 - Em andamento, 2 - Concluído

    // ---------- Arquivo chamados.csv ----------
    void salvar_chamado(const Chamado* c);       // grava o chamado no final do arquivo
    void atualizar_chamado(const Chamado* c);    // troca a linha do chamado no arquivo (ou adiciona, se o id não existir)
    Chamado* buscar_chamado(int id);             // procura pelo id; devolve um chamado novo (quem chamou deve destruir) ou NULL
    Chamado* ler_proximo_chamado(FILE* arq);     // lê o próximo chamado válido de um arquivo aberto; NULL quando acaba
    int proximo_id_chamado(void);                // maior id do arquivo + 1 (ou 1, se o arquivo não existir)

#endif // CHAMADO_H