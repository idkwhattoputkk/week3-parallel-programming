// matrices_threads.c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define N 40

int A[N][N], B[N][N], SUM[N][N], DIFF[N][N], PROD[N][N];

void *sumar(void *arg) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            SUM[i][j] = A[i][j] + B[i][j];
    return NULL;
}

void *restar(void *arg) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            DIFF[i][j] = A[i][j] - B[i][j];
    return NULL;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            A[i][j] = rand() % 2;
            B[i][j] = rand() % 2;
        }

    pthread_t t1, t2;
    pthread_create(&t1, NULL, sumar, NULL);
    pthread_create(&t2, NULL, restar, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    // Multiplicar SUM y DIFF
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            PROD[i][j] = 0;
            for (int k = 0; k < N; k++)
                PROD[i][j] += SUM[i][k] * DIFF[k][j];
        }

    printf("Multiplicación completada.\n");
    return 0;
}
