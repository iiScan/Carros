#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Funciones.h"

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    inicializar_sistema();

    int op;
    do {
        printf("  +------------------------------------------+\n");
        printf("  | MENÚ PRINCIPAL                           |\n");
        printf("  +------------------------------------------+\n");
        printf("  | 1 | Gestión de Vehículos                 |\n");
        printf("  | 2 | Gestión de Clientes                  |\n");
        printf("  | 3 | Gestión de Ventas                    |\n");
        printf("  | 0 | Salir                               |\n");
        printf("  +------------------------------------------+\n");
        printf("  Opción: ");
        op = leer_entero_validado(0, 3);

        switch (op) {
            case 1: menu_vehiculos(); break;
            case 2: menu_clientes();  break;
            case 3: menu_ventas();    break;
            case 0: printf("\n  ¡Hasta pronto! — Ruedas de Oro\n\n"); break;
            default: printf("  Opción no válida.\n");
        }
    } while (op != 0);

    return 0;
}