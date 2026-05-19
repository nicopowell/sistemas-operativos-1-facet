# 5. Para el lenguaje C, investigue qué archivos de cabecera contienen funciones y enumeraciones para llamadas al sistema.
Los archivos de cabecera (headers) principales para manejar estas operaciones en Linux son:
- `<unistd.h>`: Es el más importante; define la interfaz estándar de servicios de POSIX (como read, write, chdir).

- `<stdlib.h>`: proporciona una interfaz para llamadas al sistema como "malloc()", "realloc()",
"free()", "exit()", "system()", etc. Estas llamadas al sistema se utilizan para trabajar con la memoria dinámica, la terminación del programa y la ejecución de comandos en la línea de comandos del sistema.

- `<sys/syscall.h>`: Contiene las definiciones de los números de las llamadas al sistema (prefijos SYS_) necesarios para invocaciones directas.  

- `<time.h>`: Contiene definiciones para manipular el tiempo del sistema.  

- `<stdio.h>`: Aunque es de nivel superior, se usa para mostrar los resultados por pantalla.

## a. Describa las dos maneras que ofrece el lenguaje C para realizar llamadas al sistema.

1. **Wrappers de la biblioteca estándar (libc):** Es la forma más común. Se usa una función normal de C (como getpid()) que internamente maneja la interrupción 0x80 o la instrucción syscall por nosotros.  

2. **Llamada directa con syscall():** Se utiliza la función genérica syscall(número, argumentos). Requiere pasarle el número identificador de la función definido en `<sys/syscall.h>.`

## b. Busque información acerca de las siguientes llamadas al sistema: getcwd, chdir y time. Describa los parámetros de las mismas y qué valores retorna.

| Función | Descripción | Parámetros | Valor de retorno |
| ------- | ----------- | ---------- | ---------------- |
| `getcwd` | Obtiene la ruta del directorio de trabajo actual. | `char *buf` (donde se guarda la ruta) y `size_t size` (tamaño del buffer). | Puntero al buffer con la ruta si tiene éxito; `NULL` si falla. |
| `chdir` | Cambia el directorio de trabajo del proceso. | `const char *path` (la ruta al nuevo directorio). | 0` si tiene éxito; `-1` si hay error. |
| `time` | Obtiene el tiempo actual del sistema. | `time_t *tloc` (puntero donde guardar el resultado, puede ser `NULL`). | Segundos transcurridos desde el 1 de enero de 1970. |

## c. Escriba, compile y ejecute un programa en C que invoque estas llamadas al sistema, combinando si es posible, las dos maneras de invocar. Incluya en el código sendas presentaciones por pantallas de los resultados obtenidos.

```c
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
```

## d. Utilizando los comandos ps y strace ejecute el programa del apartado anterior para verificar los valores obtenidos y visualizar paso a paso las llamadas al sistema. Ayuda: incluya pausas en el código.

```bash
nicopowell@fedora:~/Documents/SO1/TP 2$ strace -p 7425
strace: Process 7425 attached
read(0, "\n", 1024)                     = 1
getcwd("/home/nicopowell/Documents/SO1/TP 2", 256) = 36
write(1, "Directorio actual: /home/nicopow"..., 55) = 55
time([1778029194 /* 2026-05-05T21:59:54-0300 */]) = 1778029194 (2026-05-05T21:59:54-0300)
write(1, "Segundos desde 1970: 1778029194\n", 32) = 32
write(1, "\n", 1)                       = 1
write(1, "Cambiando directorio a /tmp... ("..., 48) = 48
read(0, "\n", 1024)                     = 1
chdir("/tmp")                           = 0
getcwd("/tmp", 256)                     = 5
write(1, "Nuevo directorio: /tmp\n", 23) = 23
write(1, "\n", 1)                       = 1
write(1, "--- Fin del programa (Presione E"..., 53) = 53
read(0, "\n", 1024)                     = 1
exit_group(0)                           = ?
+++ exited with 0 +++
nicopowell@fedora:~/Documents/SO1/TP 2$ 
```

## e. Describa el significado de los valores retornados por todas las llamadas al sistema observadas.

- read(0, "\n", 1024) = 1: El programa estaba esperando una entrada en stdin (descriptor 0). El = 1 significa que leyó exitosamente 1 byte (la tecla Enter que presionaste).  

- getcwd(...) = 36: Retornó 36, que es la cantidad de caracteres (bytes) que tiene la ruta de tu carpeta actual (/home/nicopowell/Documents/SO1/TP 2).  

- write(1, "...", 55) = 55: El programa envió texto a la pantalla (stdout, descriptor 1). El = 55 confirma que el SO escribió exactamente 55 bytes.  

- time(...) = 1778029194: Retornó el valor exacto de segundos transcurridos desde el 1 de enero de 1970 hasta el momento en que se ejecutó la llamada.  

- chdir("/tmp") = 0: El = 0 es el valor estándar de éxito para esta llamada. Si hubiera fallado (por ejemplo, si la carpeta no existiera), habría devuelto -1.  

- exit_group(0): Es la llamada que termina todos los hilos del proceso. El 0 indica que el programa finalizó sin errores