# 1. En una terminal ejecute el comando pstree.

## a. ¿Qué observa? ¿En qué se diferencia con el comando ps?
Al ejecutar pstree, se observa una representación visual en forma de árbol de todos los procesos que se están ejecutando actualmente en el sistema. Esta herramienta agrupa visualmente los procesos hijos debajo de sus respectivos procesos padres, permitiendo entender la jerarquía del sistema de un vistazo.  

La diferencia fundamental con el comando ps es el formato:

- `pstree`: Se enfoca en la jerarquía y relación padre-hijo, mostrando cómo dependen unos procesos de otros de manera ramificada.

- `ps`: Muestra una lista técnica o tabla de procesos con atributos detallados (como el PID, porcentaje de CPU, memoria, estado, etc.), pero sin mostrar explícitamente la estructura de árbol de forma predeterminada.

## b. ¿Cuál es el proceso padre de todos? ¿Este es el equivalente a que proceso en UNIX?
El proceso padre de todos es systemd.

Este es el equivalente al proceso init en los sistemas UNIX tradicionales y versiones anteriores de Linux. Al igual que init, systemd es el primer proceso que inicia el núcleo y actúa como la raíz de todo el árbol de procesos del sistema.  

## c. Corra el mismo comando seguido primero por el parámetro -a y luego por el parámetro -p , es decir, “pstree -a” y “pstree -p” respectivamente, ¿Qué información se observa con uno y con el otro?
Al ejecutar estos parámetros, la información se detalla de la siguiente manera:

- `pstree -a`: Muestra los argumentos de la línea de comandos que se utilizaron para iniciar cada proceso. Esto permite ver no solo el nombre del programa, sino también los parámetros o rutas con los que fue ejecutado.

- `pstree -p`: Incluye el PID (Process ID) al lado de cada nombre de proceso. Es extremadamente útil para identificar el número de identificación único de un proceso dentro de la estructura ramificada.

## ¿Cómo podemos observar el árbol de un proceso en particular?
Para filtrar el árbol y ver solo la descendencia de un proceso específico, podemos usar el comando seguido del PID o del nombre de usuario:

- `pstree [PID]`

- `pstree [usuario]`

# 2. ¿Cuál es la system call de Linux utilizada para crear procesos?
La system call (llamada al sistema) utilizada en Linux para crear procesos es fork()

## a. ¿En qué librería o archivo cabecera de C hay alguna implementación para invocarla?
La implementación para invocar esta llamada al sistema se encuentra en la librería estándar de C, específicamente en el archivo de cabecera `<unistd.h>`, que define las interfaces de llamadas al sistema del estándar POSIX.

## b. Detalle el funcionamiento de esta system call.
fork() crea un nuevo proceso hijo que es una copia idéntica del proceso padre que lo crea, excepto por el valor de retorno que devuelve fork(). El proceso hijo comienza su ejecución inmediatamente después de la llamada a fork() y comparte el mismo código, variables y entorno que el proceso padre.

### i. ¿Qué tienen en común el proceso que la invoca y el proceso creado a partir de esa invocación? ¿Qué tienen de diferente?
- **En común:** El proceso hijo es una copia exacta del proceso padre al momento de la invocación. Ambos comparten el mismo código ejecutable, copias de los datos, la pila y el estado de los archivos abiertos.

- **Diferencias:**
    - Identificadores: Poseen distintos PID (identificador de proceso).  

    - Jerarquía: El PPID (identificador del proceso padre) del hijo es el PID del proceso que lo creó.  

    - Valor de retorno: La principal diferencia mecánica es el valor que retorna la función fork() en cada proceso.

### ii. ¿Desde qué instrucción empieza la ejecución de un código C que la invoca?
En un código C que invoca fork(), la ejecución del proceso hijo no comienza desde el principio del programa (main), sino que ambos procesos (padre e hijo) continúan la ejecución exactamente desde la instrucción inmediata posterior a la llamada fork(). El hijo hereda el contexto de ejecución, incluyendo el contador de programa del padre.

### iii. ¿Qué valores posibles retorna? ¿Qué significa cada posible valor de retorno?
La función fork() puede devolver tres tipos de valores que permiten al programa distinguir en qué proceso se encuentra:

- Valor 0: Se devuelve al proceso hijo. Indica que la creación fue exitosa y que el código se está ejecutando dentro del nuevo proceso.

- Valor mayor a 0 (PID del hijo): Se devuelve al proceso padre. Este valor representa el identificador único del proceso hijo recién creado, permitiendo al padre gestionarlo.

- Valor -1: Indica que ocurrió un error y el proceso hijo no pudo ser creado (por ejemplo, por falta de recursos en el sistema).

# 3. Escriba, compile y ejecute un programa en C que invoque a la system call para crear un proceso, presentando en pantalla el ID de cada proceso.
```c
#include <stdio.h>
#include <unistd.h>

int main() {
    // Invoco la llamada al sistema fork()
    if (fork() == 0) {
        // Bloque del proceso HIJO: fork() retorna 0 en este proceso
        printf("Soy el proceso HIJO. Mi PID es: %d\n", getpid());
    } else {
        // Bloque del proceso PADRE: fork() retorna el PID del hijo
        printf("Soy el proceso PADRE. Mi PID es: %d\n", getpid());
    }

    return 0;
}
```

## a. Modifique el código anterior para realice un ciclo repetitivo en el que se presente por pantalla el ID del proceso N veces, con N igual a 10, 20, 200, 500 y 1000.
```c
#include <stdio.h>
#include <unistd.h>

int main() {
    int i;
    int N = 10; // Cambiar este valor por 10, 20, 200, 500 y 1000 para las pruebas

    if (fork() == 0) {
        // Bloque del proceso HIJO
        for (i = 0; i < N; i++) {
            printf("HIJO - Iteracion %d - PID: %d\n", i + 1, getpid());
        }
    } else {
        // Bloque del proceso PADRE
        for (i = 0; i < N; i++) {
            printf("PADRE - Iteracion %d - PID: %d\n", i + 1, getpid());
        }
    }

    return 0;
}
```

## b. Ejecute el código varias veces (al menos cuatro veces) con cada valor de N. ¿Qué observa respecto del orden en que se imprimen los mensajes en pantalla? Explique porqué sucede esto.
Se observa que para valores pequeños de N (como N=10), el orden de los mensajes suele ser secuencial: primero termina un proceso su ciclo y luego comienza el otro. Sin embargo, al aumentar N (a partir de 200 o más), los mensajes de ambos procesos comienzan a intercalarse o mezclarse de forma irregular. Además, el orden exacto de esta mezcla varía en cada una de las ejecuciones realizadas.

Este fenómeno ocurre por el concepto de multiprogramación. La clave reside en los siguientes puntos:

- Turnos de ejecución (Quantum): El sistema operativo asigna a cada proceso un tiempo máximo de uso de la CPU llamado cuanto o time slice.

- Interrupción de Reloj: Cuando $N$ es pequeño, el proceso es capaz de terminar todo su ciclo antes de que su tiempo se agote. Con un $N$ elevado, el tiempo se termina, ocurre una interrupción de reloj y el sistema operativo retira al proceso de la CPU para dársela al otro.

- Algoritmo de Planificación: El sistema utiliza un algoritmo de planificación para decidir cuándo detener un proceso y dar servicio a otro.

- Indeterminismo: Como el planificador toma decisiones en tiempo real basadas en la carga total del sistema, prioridades y otros factores dinámicos, el orden en que se intercalan los mensajes es no determinista (imposible de predecir con exactitud).  

## c. Con éste código ¿puede distinguir cuál es el proceso padre y cuál el hijo? Explique.
La distinción se basa exclusivamente en el valor de retorno de la llamada al sistema fork():

- Proceso Hijo: Recibe el valor 0, lo que le permite ejecutar el bloque de código dentro del if.

- Proceso Padre: Recibe el PID del hijo (un valor mayor a 0), por lo que el flujo de ejecución deriva hacia el bloque else.

Además, el uso de la función getpid() permite verificar que cada proceso tiene una identificación única (PID) asignada por el sistema operativo, confirmando que son instancias separadas en la tabla de procesos.

# 4. Escriba, compile y ejecute un programa en C que pueda distinguir cuál es el proceso padre (quien invoca a la system call de creación de procesos) y el proceso hijo (el proceso creado por el que invocó a la system call).
```c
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
```

## a. En el código muestre por pantalla el ID de cada proceso una sola vez. ¿En qué orden se muestran los mensajes? ¿Por qué?
- Orden: El orden de aparición es indeterminado. En algunas ejecuciones aparecerá primero el padre y en otras el hijo.

- Por qué: Al invocar la llamada al sistema, el padre y el hijo pasan a ser procesos independientes. Como ambos están en estado Listo, el orden depende exclusivamente de cuál de los dos es seleccionado primero por el planificador para ocupar la CPU.

## b. Modifique el código como en el ejercicio anterior para mostrar el ID del proceso N veces, con los mismos valores. ¿Qué observa?
Observación: Al igual que en el ejercicio anterior, con valores bajos de $N$ los procesos suelen terminar su ráfaga completa de una vez. Al usar valores altos (N >= 200), se observa una intercalación de los mensajes en la terminal. 

Esto sucede porque la actividad de los procesos se gestiona mediante multiprogramación. Cuando un proceso agota su tiempo de uso de CPU (quantum), el sistema operativo lo retira de ejecución para dar paso al otro.

## c. Investigue “quién decide” el orden en que se muestran los mensajes por pantalla.
El encargado de decidir qué proceso se ejecuta y en qué orden se muestran los resultados es el planificador de procesos (scheduler) del núcleo del sistema operativo. Este componente utiliza algoritmos de planificación para conmutar rápidamente la CPU entre los procesos disponibles, creando la ilusión de que se ejecutan en paralelo.

# 5. Investigue qué librería o archivo cabecera de C permite crear hilos.
La librería estándar definida por el estándar IEEE 1003.1c para la gestión de hilos es Pthreads. En lenguaje C, el archivo de cabecera necesario para utilizarla es `<pthread.h>`

## a. ¿Cuál es la diferencia fundamental entre la creación de un hilo y un proceso?
La diferencia clave radica en el espacio de direcciones y la gestión de recursos:

- Espacio de direcciones: Los procesos tienen espacios de direcciones separados e independientes, por lo que requieren intervención del SO para comunicarse. En cambio, los hilos de un mismo proceso comparten el mismo espacio de direcciones.

- Unidad de medida: El proceso es la unidad de posesión de recursos (código, datos, archivos abiertos, señales). El hilo es la unidad de ejecución (tiene su propio contador de programa, registros y pila).

- Eficiencia: Los hilos son mucho más "ligeros"; crearlos o destruirlos es entre 10 y 100 veces más rápido que un proceso.  

## b.

```c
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
```

## c. Utilizando los comandos ps y strace ejecute el programa para identificar qué system call se invoca para crear los hilos. ¿Cuál es?
Utilizando el comando strace, se identificó que la llamada al sistema invocada para crear los hilos es clone3 (o su variante clone). A diferencia de un proceso creado con fork, aquí se pasan banderas como CLONE_VM y CLONE_THREAD, lo que confirma que el nuevo hilo compartirá el espacio de direcciones y recursos con el proceso padre, comportándose como una unidad de ejecución ligera dentro del mismo entorno.