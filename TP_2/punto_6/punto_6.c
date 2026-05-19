#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *archivo;
    char linea[100];

    printf("--- Abriendo archivo... (Presione Enter) ---\n");
    getchar();

    // Apertura de alto nivel
    archivo = fopen("prueba.txt", "r");

    if (archivo == NULL) {
        perror("Error al abrir el archivo");
        return 1;
    }

    // Lectura de alto nivel
    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        printf("Contenido: %s", linea);
    }

    fclose(archivo);
    printf("\n--- Archivo cerrado. ---\n");
    return 0;
}