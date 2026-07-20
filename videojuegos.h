#ifndef VIDEOJUEGOS_H
#define VIDEOJUEGOS_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>  // Para medir tiempo de ejecución

// CONSTANTES
#define MAX 100

// ESTRUCTURA: Videojuego
typedef struct {
    int codigo;
    char nombre[50];
    char genero[30];
    char plataforma[30];
    float precio;
    int disponible;
} Videojuego;

// VARIABLES GLOBALES
extern Videojuego *videojuegos;  //puntero para memoria dinámica
extern int cantidad;

//PROTOTIPOS DE FUNCIONES
void agregarVideojuego();
void mostrarVideojuegos();
void buscarVideojuego();
void cambiarEstado();
void eliminarVideojuego();

//Funciones de archivo
void guardarVideojuegos();
void cargarVideojuegos();

//Función de memoria dinámica
void inicializarMemoria();
void liberarMemoria();

//Función de optimización
void medirRendimiento();

#endif
