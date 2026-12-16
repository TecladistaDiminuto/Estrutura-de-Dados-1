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

    Fila_Chamados* fila = criar_fila(100); // agora a fila é um ponteiro, alocado pelo criar_fila

    if (fila == NULL) {
        return 1; // o criar_fila já mostrou o erro
    }

    carregar_chamados_abertos(fila); // traz do arquivo os chamados que ficaram pendentes

    executar_menu(fila);

    liberar_fila(fila); // libera a fila e os chamados que ainda estavam nela
    return 0;
}