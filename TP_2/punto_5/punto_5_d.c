#include <stdio.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <time.h>

int main() {
    char buffer[256];
    time_t segundos;

    printf("--- Iniciando programa (Presione Enter para continuar) ---\n");
    getchar(); // Pausa para observación inicial con ps

    // 1. getcwd
    if (getcwd(buffer, sizeof(buffer)) != NULL) {
        printf("Directorio actual: %s\n", buffer);
    }

    // 2. time usando la forma DIRECTA (syscall)
    // Usamos el nombre simbólico SYS_time
    syscall(SYS_time, &segundos);
    printf("Segundos desde 1970: %ld\n", segundos);

    printf("\nCambiando directorio a /tmp... (Presione Enter)\n");
    getchar(); // Pausa para ver el cambio con strace 

    // 3. chdir
    if (chdir("/tmp") == 0) {
        getcwd(buffer, sizeof(buffer));
        printf("Nuevo directorio: %s\n", buffer);
    } else {
        perror("Error al cambiar de directorio");
    }

    printf("\n--- Fin del programa (Presione Enter para salir) ---\n");
    getchar();
    return 0;
}