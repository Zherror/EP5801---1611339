#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "../arenas/arena_linear.h"
#include "func.h"

void imprimision() {
    char text[1024];

    printf("Ingrese su texto (que nadie lo vea): ");
    scanf(" %s", text);
    
    uint8_t array[strlen(text)];
    s_arena_linear arena = arena_linear_create(array, strlen(text));

    char* para_imprir = arena_linear_allocate(&arena, strlen(text), (void*)text);
    
    printf("\nSu texto fue: ");
    fflush(stdout);
    imprimir(para_imprir, strlen(para_imprir));
}

void calculasion() {
    
}
