# 6. Escriba, compile y ejecute un programa en lenguaje C que permita abrir un archivo de texto, el cual debe contener al menos dos líneas.

```c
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
```

## a. Utilice nuevamente los comandos ps y strace para visualizar las llamadas al sistema invocadas.
```bash
nicopowell@fedora:~/Documents/SO1/TP_2/punto_6$ strace -p 8857
strace: Process 8857 attached
read(0, "\n", 1024)                     = 1
openat(AT_FDCWD, "prueba.txt", O_RDONLY) = 3
fstat(3, {st_mode=S_IFREG|0644, st_size=53, ...}) = 0
read(3, "linea 1, prueba archivo de texto"..., 4096) = 53
write(1, "Contenido: linea 1, prueba archi"..., 44) = 44
read(3, "", 4096)                       = 0
close(3)                                = 0
write(1, "Contenido: linea 2, lorem ipsum\n", 32) = 32
write(1, "--- Archivo cerrado. ---\n", 25) = 25
exit_group(0)                           = ?
+++ exited with 0 +++
nicopowell@fedora:~/Documents/SO1/TP_2/punto_6$ 
```

## b. Observe de qué manera realiza el sistema operativo la apertura y lectura del archivo, comparándola con la forma que lo hace con su código de C. ¿Qué diferencias encuentra?
Al observar el strace, se nota una diferencia clara de niveles de abstracción:
- En C (Alto Nivel): Usamos funciones como fopen() y fgets() que nos permiten pensar en "flujos de datos" y "líneas de texto".  
- En el SO (Bajo Nivel): El sistema operativo no entiende el concepto de "línea". Él utiliza descriptores de archivo (números enteros) y opera sobre bloques de bytes.  
- Diferencia clave: Mientras que en C pedimos leer una línea, el SO realiza un read() de un bloque grande (en este caso, pidió 4096 bytes de una sola vez) para ser más eficiente, aunque el archivo solo tuviera 53 bytes. El SO "oculta" la complejidad de los sectores del disco y te entrega los datos ya procesados.  

## c. Describa todas las llamadas al sistema invocadas por el programa y sus valores de retorno.
- read (sobre descriptor 0): Esta llamada lee la entrada desde el teclado (entrada estándar). El valor de retorno 1 indica que el núcleo leyó exitosamente un byte, correspondiente a la tecla Enter que presionaste para continuar la ejecución.  
- openat: Es la versión moderna de open que utiliza el sistema para abrir el archivo prueba.txt en modo solo lectura (O_RDONLY). Retorna el valor 3, que es el File Descriptor (un entero) asignado por el kernel para identificar este archivo en las operaciones siguientes.  
- fstat: Se invoca para obtener metadatos del archivo, como su tamaño, tipo y permisos de acceso. El retorno 0 confirma que la operación fue exitosa, permitiendo al programa conocer, por ejemplo, que el archivo pesa 53 bytes.
- read (sobre descriptor 3): Transfiere los datos del archivo desde el almacenamiento físico hacia un buffer en la memoria del programa. El retorno de 53 indica la cantidad de bytes leídos; el segundo llamado con retorno 0 es la señal del kernel de que se ha alcanzado el final del archivo (EOF).
- write (sobre descriptor 1): Envía la información procesada hacia la pantalla (salida estándar). Los valores de retorno coinciden con la cantidad de caracteres que el sistema operativo logró imprimir efectivamente en la terminal.
- close: Rompe el vínculo entre el proceso y el descriptor de archivo 3, liberando el recurso en la tabla de archivos del sistema operativo. El retorno 0 indica que el cierre se realizó correctamente.
- exit_group: Es la llamada final que termina la ejecución de todos los hilos del programa y devuelve el control al sistema operativo. El parámetro 0 indica una finalización exitosa sin errores.  

## d. Respecto a la primera función del sistema operativo ¿qué conclusiones puede obtener?
Respecto a la primera función del sistema operativo (como interfaz usuario/hardware o máquina extendida), se obtienen las siguientes conclusiones:

- Abstracción: El SO actúa como una capa que crea "buenas abstracciones" (como el concepto de archivo) para brindar una interfaz amigable al programador.  


- Ocultamiento: El SO oculta los detalles horribles y complejos del hardware (como manejar los cabezales de un disco o sectores físicos).  


- Simplificación: Gracias a esta función, el programador puede manipular datos con simples llamadas (read/write) sin tener que leer manuales de 450 páginas sobre cómo funciona un disco SATA específico.