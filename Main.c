#ifdef _WIN32
    #include <windows.h>
#endif
#include <stdio.h>
#include "Fila_Chamados.h"
#include "Menu.h"

int main() {

    #ifdef _WIN32
        SetConsoleOutputCP(65001); // acentos na saída (tela)
        SetConsoleCP(65001);       // acentos na entrada (o que o usuário digita)
    #endif

    Fila_Chamados fila = criar_fila(100); // os chamados acumulam entre execuções, então a capacidade é maior
    carregar_chamados_abertos(&fila);     // traz do arquivo os chamados que ficaram pendentes

    executar_menu(&fila);

    liberar_fila(&fila);
    return 0;
}