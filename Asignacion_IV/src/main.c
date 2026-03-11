#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arenas/arena_linear.h"
#include "arenas/arena_stack.h"
#include "func/func.h"

int main() {
    printf("Test de Arena Lineal con memoria estática:\n\n");

    // Como es estática, se le va a pasar un arreglo uint8_t con el tamaño que se desea que tenga la arena.
    uint8_t array_1[24];
    s_arena_linear a_lineal = arena_linear_create(array_1, sizeof(array_1));

    // Añadiendo memoria a la arena
    char* val1 = arena_linear_allocate(&a_lineal, sizeof((char []){"Hola mundo!"}), (void*)(char []){"Hola mundo!"});
    int* val2 = arena_linear_allocate(&a_lineal, sizeof((int []){1, 2, 3}), (void*)(int []){1, 2, 3});

    //Ejecutamos prueba
    printf("%i! %i! %i! %s\n\n", val2[0], val2[1], val2[2], val1);

    printf("Test de Arena Stack con memoria estática:\n\n");

    // Como es estática, se le va a pasar un arreglo uint8_t con el tamaño que se desea que tenga la arena.
    uint8_t array_2[175];
    s_arena_stack a_stack = arena_stack_create(array_2, sizeof(array_2));

    // Añadiendo memoria a la arena
    arena_stack_push(&a_stack, sizeof((char []){"Hello World!"}), (void*)(char []){"Hello World!"});
    arena_stack_push(&a_stack, sizeof((int []){3, 2, 1}), (void*)(int []){3, 2, 1});

    // Creamos las variables donde se almacenaran los datos
    char val3[13];
    int val4[3];

    // Agregamos los datos a las variables para luego imprimir
    arena_stack_pop(&a_stack, &val4);
    arena_stack_pop(&a_stack, &val3);

    //Ejecutamos prueba
    printf("%i! %i! %i! %s\n\n", val4[0], val4[1], val4[2], val3);

    // Limpiar terminal
    char state;
    printf("Ingrese 'n' para continuar: ");
    scanf(" %c", &state);

    if (state == 'n') {
        system("clear");
    }

    // Pasamos a las funciones
    printf("Ingrese 'i' para imprimir o 'c' para calcular: ");
    scanf(" %c", &state);

    if (state == 'i') {
        system("clear");
        printf("Programa mágico: Ingrese una palabra sin que nadie la sepa y el programa le dirá cual fue.\n\n");
        imprimision();

    } else if (state == 'c') {
        system("clear");
        printf("Ingrese la operacion a realizar (no soporta flotantes por el momento):\n\n");
        calculasion();
    }
    

    return 0;
}