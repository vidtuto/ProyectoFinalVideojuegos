#include "videojuegos.h"

int main() {
    int opcion;

    // Inicializar memoria dinamica
    inicializarMemoria();

    cargarVideojuegos();

    printf("\n");
    printf("========================================\n");
    printf("   SISTEMA DE GESTION DE VIDEOJUEGOS    \n");
    printf("   Proyecto Integrador - Programacion   \n");
    printf("========================================\n");

    do {
        // Limpiar pantalla
        system("cls");

        // Mostrar menu
        printf("\n");
        printf("========================================\n");
        printf("         MENU PRINCIPAL                 \n");
        printf("========================================\n");
        printf("  1. Agregar videojuego                 \n");
        printf("  2. Mostrar todos los juegos           \n");
        printf("  3. Buscar juego por codigo            \n");
        printf("  4. Cambiar estado (Disponible/Prestado)\n");
        printf("  5. Eliminar juego                     \n");
        printf("  6. Guardar en archivo                 \n");
        printf("  7. Cargar desde archivo               \n");
        printf("  8. Medir rendimiento                  \n");
        printf("  9. Salir                              \n");
        printf("========================================\n");
        printf("  Juegos en coleccion: %d\n", cantidad);
        printf("  Memoria usada: %lu bytes\n", cantidad * sizeof(Videojuego));
        printf("========================================\n");
        printf("  Elige una opcion (1-9): ");

        scanf("%d", &opcion);

        // Ejecutar opcion
        switch(opcion) {
            case 1:
                agregarVideojuego();
                break;
            case 2:
                mostrarVideojuegos();
                break;
            case 3:
                buscarVideojuego();
                break;
            case 4:
                cambiarEstado();
                break;
            case 5:
                eliminarVideojuego();
                break;
            case 6:
                guardarVideojuegos();
                break;
            case 7:
                cargarVideojuegos();
                break;
            case 8:
                medirRendimiento();
                break;
            case 9:
                printf("\n========================================\n");
                printf("  Gracias por utilizar el sistema.     \n");
                printf("========================================\n");
                break;
            default:
                printf("\nOpcion incorrecta. Elige 1-9.\n");
        }

        // Pausa
        printf("\n");
        system("pause");  // Windows

    } while(opcion != 9);

    // Liberar memoria al salir
    liberarMemoria();

    return 0;
}
