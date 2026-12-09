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

    Fila_Chamados fila = criar_fila(10); // Inicializa a fila com capacidade para 10 chamados

    //1. criar entidades de teste
    Usuario u1 = criar_usuario(1, "Emerson", "Sistemas de Informacao");
    salvar_usuario(&u1); // Salva o usuário no arquivo CSV

    Usuario u2 = criar_usuario(2,"Ana", "Financeiro");
    salvar_usuario(&u2); // Salva o usuário no arquivo CSV

    Usuario achado;
    if(buscar_usuario(1,&achado)){
        printf("Usuário encontrado: %s (%s)\n", achado.nome, achado.departamento);
    } else {
        printf("Usuário não encontrado.\n");
    }

    Tecnico t1 = criar_tecnico(101, "Carlos", "Redes / Software");
    salvar_tecnico(&t1); // Salva o técnico no arquivo CSV

    //2. Criar e enfileirar chamados
    Chamado c1 = abrir_chamado(1,u1, "Computador não liga no laboratório");
    enfileirar_chamado(&fila, c1);
    atualizar_chamado(&c1); // grava o chamado novo (ou reaproveita a linha, se o id já existir)
    
    
    Chamado lido;
    if (buscar_chamado(1,&lido)){
        printf("--- CHAMADO LIDO DO ARQUIVO ---\n");
        exibir_chamado(&lido);
    } else {
        printf("Chamado não encontrado.\n");
    }

    //3. Exibir fila pendente
    printf ("--- CHAMADOS PENDENTES ---\n");
    listar_chamados(fila); //possivelmente aqui há um erro, pois a função listar_chamados não foi definida no código fornecido. Certifique-se de implementar essa função para exibir os chamados na fila.

    //4.Técnico atende o chamado
    Chamado c_atendimento = desenfileirar_chamado(&fila);
    atender_chamado(&c_atendimento, t1);
    fechar_chamado (&c_atendimento, "fonte trocada com sucesso");

    atualizar_chamado(&c_atendimento); // grava no arquivo o chamado concluído

    printf ("--- CHAMADO RESOLVIDO ---\n");
    exibir_chamado(&c_atendimento);

    return 0;
}
