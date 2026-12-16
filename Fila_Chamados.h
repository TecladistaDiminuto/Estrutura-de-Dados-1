#ifndef FILA_CHAMADOS_H

    #define FILA_CHAMADOS_H

    #include "Chamado.h"

    // Tipo "opaco": os campos ficam escondidos dentro do Fila_Chamados.c
    typedef struct Fila_Chamados Fila_Chamados;

    Fila_Chamados* criar_fila(int capacidade); // aloca a fila com a capacidade informada; devolve NULL se der erro
    void liberar_fila(Fila_Chamados* f);       // libera a fila e também os chamados que ainda estiverem nela

    // Devolve 1 se o chamado entrou (a fila passa a ser a dona dele) ou 0 se a fila estava cheia (o chamado continua sendo de quem chamou)
    int enfileirar_chamado(Fila_Chamados* f, Chamado* c);

    // Remove e devolve o primeiro chamado (quem recebe passa a ser o dono e deve destruir). Devolve NULL se a fila estiver vazia
    Chamado* desenfileirar_chamado(Fila_Chamados* f);

    int fila_vazia(const Fila_Chamados* f);
    int fila_cheia(const Fila_Chamados* f);
    void listar_chamados(const Fila_Chamados* f);           // mostra todos os chamados da fila, do primeiro ao último
    void carregar_chamados_abertos(Fila_Chamados* f);       // enfileira os chamados abertos (status 0) que estão no chamados.csv

#endif // FILA_CHAMADOS_H