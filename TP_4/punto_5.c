#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_HILOS 5

// Función que ejecutará cada hilo
void* mensaje_hilo(void* arg) {
    int id = *(int*)arg;
    printf("Hola, soy el HILO identificador: %d\n", id);
    return NULL;
}

int main() {
    printf("--- Iniciando programa ---\n");
    getchar();

    pthread_t hilos[NUM_HILOS];
    int ids[NUM_HILOS];
    int i;

    // Ciclo repetitivo para crear los hilos
    for (i = 0; i < NUM_HILOS; i++) {
        ids[i] = i + 1;
        // pthread_create es la función de la librería para iniciar el hilo
        pthread_create(&hilos[i], NULL, mensaje_hilo, &ids[i]);
    }

    // Esperar a que todos los hilos terminen
    for (i = 0; i < NUM_HILOS; i++) {
        pthread_join(hilos[i], NULL);
    }

    printf("Todos los hilos han finalizado.\n");
    return 0;
}