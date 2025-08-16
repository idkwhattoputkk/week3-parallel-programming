// randomizer.c
// Uso: ./randomizer <cantidad> <maximo>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <cantidad> <maximo>\n", argv[0]);
        return EXIT_FAILURE;
    }
    int cantidad = atoi(argv[1]);
    int maximo = atoi(argv[2]);
    srand(time(NULL));
    for (int i = 0; i < cantidad; i++) {
        printf("%d\n", rand() % (maximo + 1));
    }
    return EXIT_SUCCESS;
} 
