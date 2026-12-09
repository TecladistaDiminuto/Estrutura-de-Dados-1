#ifdef _WIN32
    #include <windows.h>
#endif
#include <stdio.h>
#include "Entidades.h"
#include "Chamado.h"
#include "Fila_Chamados.h"

int main() {

    #ifdef _WIN32
        SetConsoleOutputCP(65001); // Configura a saída do console para UTF-8 no Windows
    #endif

    Fila_Chamados fila = criar_fila(10);

    // Entidades de teste (só são gravadas se o id ainda não existir)
    Usuario u1 = criar_usuario(1, "Emerson", "Sistemas de Informacao");
    salvar_usuario(&u1);
    Tecnico t1 = criar_tecnico(101, "Carlos", "Redes / Software");
    salvar_tecnico(&t1);

    // Traz do arquivo os chamados que ficaram pendentes na última execução
    carregar_chamados_abertos(&fila);
    printf("--- CHAMADOS PENDENTES AO INICIAR ---\n");
    listar_chamados(fila);

    // Abre dois chamados novos, com ids gerados automaticamente
    Chamado c1 = abrir_chamado(proximo_id_chamado(), u1, "Computador não liga no laboratório");
    enfileirar_chamado(&fila, c1);
    atualizar_chamado(&c1); // grava ANTES de gerar o próximo id

    Chamado c2 = abrir_chamado(proximo_id_chamado(), u1, "Impressora sem toner");
    enfileirar_chamado(&fila, c2);
    atualizar_chamado(&c2);

    // O técnico atende o primeiro da fila
    Chamado atendimento = desenfileirar_chamado(&fila);

    if (atendimento.id_chamado != -1) { // -1 significa que a fila estava vazia
        atender_chamado(&atendimento, t1);
        fechar_chamado(&atendimento, "Atendimento concluido com sucesso");
        atualizar_chamado(&atendimento);

        printf("--- CHAMADO RESOLVIDO ---\n");
        exibir_chamado(&atendimento);
    }

    liberar_fila(&fila);
    return 0;
}
