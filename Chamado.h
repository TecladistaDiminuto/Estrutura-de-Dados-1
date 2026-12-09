#ifndef CHAMADO_H

    #define CHAMADO_H

    #include "Entidades.h" // inclui o cabeçalho Entidades.h para usar as estruturas Usuario e Tecnico
    #include <stdio.h>
    typedef struct {
        int id_chamado; 
        Usuario solicitante; 
        Tecnico tecnico_responsavel;
        char descricao[255];
        char resposta[255];
        int status; // 0 - Aberto, 1 - Em andamento, 2 - Concluído

    } Chamado; // Características do Chamado

    // Funções para criar e manipular chamados

    Chamado abrir_chamado(int id, Usuario u, const char* desc); //Cria e preenche um chamado do zero.
    void atender_chamado(Chamado* c, Tecnico t); // Atribui um técnico responsável ao chamado e muda o status para "Em andamento".
    void fechar_chamado(Chamado* c, const char* resposta); // Escreve a resposta do técnico e muda o status para "Concluído".
    void exibir_chamado(const Chamado* c); // Exibe as informações do chamado, incluindo o status e a resposta, se houver.
    void salvar_chamado(const Chamado* c); // Grava o chamado no arquivo chamados.csv
    void atualizar_chamado(const Chamado* c); // Atualiza as informações de um chamado existente no arquivo chamados.csv

    int buscar_chamado(int id, Chamado* destino); // Procura o chamado no arquivo chamados.csv; retorna 1 se achou, 0 se não achou; se achou, copia os dados para destino

    int ler_proximo_chamado(FILE* arq, Chamado* c); // Lê o próximo chamado válido de um arquivo aberto; retorna 0 quando acaba o arquivo ou quando encontra uma linha inválida; retorna 1 se leu um chamado válido e preenche c
    int proximo_id_chamado(void); // maior id do chamados.csv + 1 (ou 1, se o arquivo não existir)
    
#endif // CHAMADO_H