#include "videojuegos.h"

Videojuego *videojuegos = NULL;
int cantidad = 0;
int capacidad = MAX;

void msj(char *t) {
    printf("\n========================================\n");
    printf("   %s\n", t);
    printf("========================================\n");
}

void leer(char *d, int t, char *m) {
    printf("%s", m);
    fgets(d, t, stdin);
    d[strcspn(d, "\n")] = 0;
}

int buscar(int cod) {
    for (int i = 0; i < cantidad; i++) {
        if (videojuegos[i].codigo == cod) return i;
    }
    return -1;
}

void expandir() {
    capacidad += 10;
    videojuegos = (Videojuego *)realloc(videojuegos, capacidad * sizeof(Videojuego));
    if (!videojuegos) {
        printf("\nERROR: Sin memoria.\n");
        exit(1);
    }
}

void inicializarMemoria() {
    videojuegos = (Videojuego *)malloc(capacidad * sizeof(Videojuego));
    if (!videojuegos) {
        printf("\nERROR: Sin memoria.\n");
        exit(1);
    }
    printf("\nMemoria inicializada.\n");
}

void liberarMemoria() {
    if (videojuegos) {
        free(videojuegos);
        videojuegos = NULL;
        printf("\nMemoria liberada.\n");
    }
}

void agregarVideojuego() {
    if (cantidad >= capacidad) expandir();
    msj("AGREGAR VIDEOJUEGO");
    printf("Codigo: ");
    scanf("%d", &videojuegos[cantidad].codigo);
    getchar();
    leer(videojuegos[cantidad].nombre, 50, "Nombre: ");
    leer(videojuegos[cantidad].genero, 30, "Genero: ");
    leer(videojuegos[cantidad].plataforma, 30, "Plataforma: ");
    do {
        printf("Precio: $");
        scanf("%f", &videojuegos[cantidad].precio);
        if (videojuegos[cantidad].precio < 0) printf("No puede ser negativo.\n");
    } while (videojuegos[cantidad].precio < 0);
    videojuegos[cantidad].disponible = 1;
    cantidad++;
    printf("\nAgregado. Total: %d | Memoria: %d bytes\n", cantidad, cantidad * sizeof(Videojuego));
}

void mostrarVideojuegos() {
    if (!cantidad) {
        printf("\nNo hay juegos.\n");
        return;
    }
    msj("LISTA DE VIDEOJUEGOS");
    printf("Total: %d juegos\n\n", cantidad);
    for (int i = 0; i < cantidad; i++) {
        printf("%d. %s\n", i + 1, videojuegos[i].nombre);
        printf("   Codigo: %d | Genero: %s\n", videojuegos[i].codigo, videojuegos[i].genero);
        printf("   Plataforma: %s | Precio: $%.2f\n", videojuegos[i].plataforma, videojuegos[i].precio);
        printf("   Estado: %s\n", videojuegos[i].disponible ? "Disponible" : "Prestado");
        printf("   ------------------------------------\n");
    }
}

void buscarVideojuego() {
    if (!cantidad) {
        printf("\nNo hay juegos.\n");
        return;
    }
    msj("BUSCAR VIDEOJUEGO");
    int cod;
    printf("Codigo: ");
    scanf("%d", &cod);
    clock_t ini = clock();
    int pos = buscar(cod);
    clock_t fin = clock();
    if (pos == -1) {
        printf("\nNo existe.\n");
        return;
    }
    printf("\nNombre: %s\nGenero: %s\nPlataforma: %s\nPrecio: $%.2f\nEstado: %s\n",
           videojuegos[pos].nombre, videojuegos[pos].genero,
           videojuegos[pos].plataforma, videojuegos[pos].precio,
           videojuegos[pos].disponible ? "Disponible" : "Prestado");
    printf("\nTiempo: %.6f seg\n", (double)(fin - ini) / CLOCKS_PER_SEC);
}

void cambiarEstado() {
    if (!cantidad) {
        printf("\nNo hay juegos.\n");
        return;
    }
    msj("CAMBIAR ESTADO");
    int cod;
    printf("Codigo: ");
    scanf("%d", &cod);
    int pos = buscar(cod);
    if (pos == -1) {
        printf("\nNo existe.\n");
        return;
    }
    videojuegos[pos].disponible = !videojuegos[pos].disponible;
    printf("\nEstado: %s\n", videojuegos[pos].disponible ? "Disponible" : "Prestado");
}

void eliminarVideojuego() {
    if (!cantidad) {
        printf("\nNo hay juegos.\n");
        return;
    }
    msj("ELIMINAR VIDEOJUEGO");
    int cod;
    printf("Codigo: ");
    scanf("%d", &cod);
    int pos = buscar(cod);
    if (pos == -1) {
        printf("\nNo existe.\n");
        return;
    }
    char nom[50];
    strcpy(nom, videojuegos[pos].nombre);
    for (int i = pos; i < cantidad - 1; i++) {
        videojuegos[i] = videojuegos[i + 1];
    }
    cantidad--;
    printf("\n'%s' eliminado. Total: %d\n", nom, cantidad);
}

void guardarVideojuegos() {
    if (!cantidad) {
        printf("\nNo hay juegos.\n");
        return;
    }
    FILE *f = fopen("videojuegos.txt", "w");
    if (!f) {
        printf("\nERROR: No se pudo crear archivo.\n");
        return;
    }
    for (int i = 0; i < cantidad; i++) {
        fprintf(f, "%d\n%s\n%s\n%s\n%.2f\n%d\n",
                videojuegos[i].codigo,
                videojuegos[i].nombre,
                videojuegos[i].genero,
                videojuegos[i].plataforma,
                videojuegos[i].precio,
                videojuegos[i].disponible);
    }
    fclose(f);
    msj("GUARDADO");
    printf("Total: %d | Archivo: videojuegos.txt\n", cantidad);
}

void cargarVideojuegos() {
    FILE *f = fopen("videojuegos.txt", "r");
    if (!f) {
        printf("\nNo existe archivo. Iniciando vacio.\n");
        return;
    }
    int carg = 0;
    while (carg < capacidad && fscanf(f, "%d\n", &videojuegos[carg].codigo) == 1) {
        fgets(videojuegos[carg].nombre, 50, f);
        videojuegos[carg].nombre[strcspn(videojuegos[carg].nombre, "\n")] = 0;
        fgets(videojuegos[carg].genero, 30, f);
        videojuegos[carg].genero[strcspn(videojuegos[carg].genero, "\n")] = 0;
        fgets(videojuegos[carg].plataforma, 30, f);
        videojuegos[carg].plataforma[strcspn(videojuegos[carg].plataforma, "\n")] = 0;
        fscanf(f, "%f\n", &videojuegos[carg].precio);
        fscanf(f, "%d\n", &videojuegos[carg].disponible);
        carg++;
    }
    fclose(f);
    cantidad = carg;
    msj("CARGADO");
    printf("Total: %d | Archivo: videojuegos.txt\n", cantidad);
}

void medirRendimiento() {
    if (!cantidad) {
        printf("\nNo hay juegos.\n");
        return;
    }
    msj("RENDIMIENTO");
    int cod = videojuegos[cantidad - 1].codigo;
    clock_t ini = clock();
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < cantidad; j++) {
            if (videojuegos[j].codigo == cod) break;
        }
    }
    clock_t fin = clock();
    double t = (double)(fin - ini) / CLOCKS_PER_SEC;
    printf("\nElementos: %d | Memoria: %lu bytes\n", cantidad, cantidad * sizeof(Videojuego));
    printf("Tiempo (1000 iter): %.6f seg | Promedio: %.6f seg\n", t, t / 1000);
    printf("\nOptimizacion:\n1. Busqueda binaria\n2. Tablas hash\n3. Reducir memoria\n");
}
