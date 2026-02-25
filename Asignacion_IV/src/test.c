#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "arenas/arena_stack.h"
#include "func/func.h"

int main() {
    uint8_t array[1024];
    s_arena_stack arena = arena_stack_create(array, sizeof(array));
    
    printf("Para usar la calculadora ingrese cada dato, uno por uno. Para terminar la operacion, escriba '0': \n");

    float k;
    while (arena.offset != arena.max_size) {
        printf("Ingrese su valor (o '0' para calcular lo que lleva): ");
        scanf(" %f", &k);

        if (k == 0) {
            printf("t");
            break;
        } else {
            arena_stack_push(&arena, sizeof(float), (void*)&k);
        }
    }

    while (arena.offset != 0) {
        arena_stack_pop(&arena, (void*)&k);

        if ()
    }

    printf("%f", k);

    return 0;
}