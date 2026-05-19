#include <stdio.h>
#include <unistd.h>

int main() {
    if (fork() == 0) {
        // Bloque del proceso HIJO
        printf("Soy el proceso HIJO (PID: %d)\n", getpid());
    } else {
        // Bloque del proceso PADRE
        printf("Soy el proceso PADRE (PID: %d)\n", getpid());
    }

    return 0;
}