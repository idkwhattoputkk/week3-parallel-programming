// prod_cons.c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 10
int buffer[N];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t lleno = PTHREAD_COND_INITIALIZER;
pthread_cond_t vacio = PTHREAD_COND_INITIALIZER;

int count = 0; // elementos en buffer

void *productor(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        while (count == N)
            pthread_cond_wait(&vacio, &mutex);
        int valor = rand() % 100 + 1;
        buffer[count++] = valor;
        printf("Productor produjo %d (count=%d)\n", valor, count);
        pthread_cond_signal(&lleno);
        pthread_mutex_unlock(&mutex);
        sleep(rand() % 2);
    }
    return NULL;
}

void *consumidor(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        while (count == 0)
            pthread_cond_wait(&lleno, &mutex);
        int valor = buffer[--count];
        printf("Consumidor consumió %d (count=%d)\n", valor, count);
        pthread_cond_signal(&vacio);
        pthread_mutex_unlock(&mutex);
        sleep(rand() % 2);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t prod1, prod2, cons1, cons2;
    pthread_create(&prod1, NULL, productor, NULL);
    pthread_create(&prod2, NULL, productor, NULL);
    pthread_create(&cons1, NULL, consumidor, NULL);
    pthread_create(&cons2, NULL, consumidor, NULL);
    pthread_join(prod1, NULL);
    pthread_join(prod2, NULL);
    pthread_join(cons1, NULL);
    pthread_join(cons2, NULL);
    return 0;
}
