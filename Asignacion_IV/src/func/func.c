#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <ctype.h>
#include "../arenas/arena_linear.h"
#include "../arenas/arena_stack.h"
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

int calcular (s_arena_stack* arena) {
    int o = 1;
    int n = 0;
    char m;
    arena_stack_pop(arena, &m);

    if (m == '*') {
        arena_stack_pop(arena, &m);
        n = (int)m;

        arena_stack_pop(arena, &m);
        if (m == '+' || m == '-' || m == '*' || m == '/') {
            char a = m;

            arena_stack_pop(arena, &m);
            m = (char)(n * (int)m);

            arena_stack_push(arena, sizeof(char), &m);
            m = a;
        } else {
            n = n * (int)m;
            o = 0;
        }
    } else if (m == '/') {
        arena_stack_pop(arena, &m);
        n = (int)m;

        arena_stack_pop(arena, &m);
        if (m == '+' || m == '-' || m == '*' || m == '/') {
            char a = m;

            arena_stack_pop(arena, &m);
            m = (char)((int)m / n);

            arena_stack_push(arena, sizeof(char), &m);
            m = a;
        } else {
            n = (int)m / n;
            o = 0;
        }
    }

    if (m == '+') {
        arena_stack_pop(arena, &m);
        n = calcular(arena) + (int)m;
    } else if (m == '-') {
        arena_stack_pop(arena, &m);
        n = calcular(arena) - (int)m;
    } else if (o) {
        n += (int)m;
    }

    return n;
}

void calculasion() {
    uint8_t array[1024];
    s_arena_stack arena = arena_stack_create(array, sizeof(array));

    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    char input[1024]; char test[1024];
    fgets(input, sizeof(input), stdin);

    char c1 = 0;
    char c2[2] = {0, 0};
    for (int i = 0; i < sizeof(input); i++) {
        if (input[i] == '\0') {
            arena_stack_push(&arena, sizeof(char), &c1);
            arena_stack_push(&arena, sizeof(char), &c2[1]);
            break;
        } else if (input[i] != ' ') {
            if (isdigit(input[i]) != 0) {
                c1 *= 10;
                c1 += input[i] - 48;
            } else if (input[i] == '+' || input[i] == '-' || input[i] == '*' || input[i] == '/') {
                c2[0] = input[i];
            }

            if (c1 != 0 && c2[0] != 0) {
                arena_stack_push(&arena, sizeof(char), &c1);
                c1 = 0;

                if (c2[1] != 0) {
                    arena_stack_push(&arena, sizeof(char), &c2[1]);
                    c2[1] = 0;
                }

                if (c2[0] != 0) {
                    c2[1] = c2[0];
                    c2[0] = 0;
                }
            } else if (c2[0] != 0 && c2[1] !=0) {
                c2[0] = 0;
            }
        }
    }

    int t = calcular(&arena);
    printf("Es %i\n", t);
}
