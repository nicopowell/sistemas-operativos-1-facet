# 1. Explique:

## a. La diferencia entre algoritmos “preemptive” y “non-preemptive”.
La diferencia fundamental radica en el control que ejerce el sistema operativo sobre el procesador y el modo de retirar un proceso de la CPU:

- Algoritmos No Apropiativos o No Expulsivos (Non-preemptives): El proceso retiene el uso de la CPU y solo la abandona de forma completamente voluntaria, es decir, cuando finaliza su ejecución o cuando se bloquea (por ejemplo, a la espera de una operación de E/S). El núcleo del sistema operativo no interviene para forzar el retiro del proceso antes de que este decida soltar el recurso.

- Algoritmos Apropiativos o Expulsivos (Preemptives): El uso de la CPU por parte del proceso está controlado activamente por el núcleo del sistema operativo. El SO puede retirar (desalojar) un proceso del procesador de manera forzada por motivos como la expiración de su cuota de tiempo (quantum) o ante el ingreso a la cola Ready de un proceso con mayor prioridad.

## b. ¿Cuál de los dos tipos provoca mayor “overhead” en el sistema y por qué?
Los algoritmos apropiativos (preemptives) son los que provocan un mayor overhead (sobrecarga) en el sistema.

¿Por qué?
Esto se debe al gran número de cambios de procesos (context switches) que generan en comparación con los esquemas no apropiativos. Cada vez que el temporizador (timer) interrumpe un proceso porque se le venció el quantum, o cuando aparece un proceso más prioritario, el sistema operativo debe ejecutar rutinas de no cómputo para salvar el estado del proceso actual, gestionar colas, seleccionar el nuevo proceso a ejecutar y restaurar su contexto. Toda esta administración consume ciclos útiles de la CPU que no se destinan al cómputo neto del usuario.

## c. ¿Qué técnicas de planificación pueden degenerar en FCFS? ¿En qué condiciones?
A partir de los algoritmos analizados en el módulo, existen dos técnicas principales que pueden terminar comportándose exactamente como un First-Come, First-Served (FCFS):

Round Robin (RR): Degenera en FCFS si el tamaño del quantum (cuota de tiempo) asignado es muy grande. Si el quantum es lo suficientemente extenso como para que cualquier proceso termine su ráfaga de CPU o se bloquee voluntariamente antes de que expire el tiempo, el temporizador nunca llegará a expulsarlo. Así, el orden de ejecución lo dictará puramente el orden de llegada a la cola, eliminando el comportamiento circular.

Shortest-Job-First (SJF) / Shortest Remaining Time (SRT) / Planificación por Prioridades: Estos algoritmos utilizan FCFS como un mecanismo de desempate secundario. Específicamente:

SJF / SRT: Degenera en FCFS en la condición de que todos los procesos que se encuentren en la cola posean exactamente el mismo tiempo de servicio futuro.

Prioritario: Degenera en FCFS en la condición de que varios procesos compartan idéntico nivel de prioridad.

# 2. El esquema de planificación basado en colas multinivel con realimentación visto en la teoría, normalmente se implementa aumentado el quantum a medida que baja la prioridad. ¿Qué efecto en los procesos se busca conseguir que es similar al producido por uno los algoritmos vistos? Explique porqué.
El efecto que se busca conseguir es favorecer a los procesos cortos y nuevos frente a los procesos largos (viejos). Este comportamiento emula de forma dinámica lo que hace el algoritmo Shortest-Job-First (SJF).

¿Por qué?
- Filtrado dinámico: Todo proceso entra con máxima prioridad y un quantum chico. Si es corto, termina rápido y sale del sistema.

- Penalización: Si el proceso es largo, consume su tiempo, es desalojado y se lo baja a una cola de menor prioridad (pero con un quantum más grande).

- Ventaja sobre SJF: Logra el mismo objetivo óptimo de priorizar los trabajos cortos sin tener la desventaja de tener que conocer de antemano (a priori) la duración real del proceso. El sistema lo descubre solo sobre la marcha.

# 3. Considere una variante del algoritmo Round Robin, en donde los elementos de la cola Ready son punteros a los distintos PCB.

## a. ¿Cuál es el efecto de poner dos punteros al mismo PCB en dicha cola?
El proceso recibirá el doble de tiempo de CPU en cada ronda. Al recorrer la cola circular de Round Robin, el planificador encontrará el proceso dos veces, otorgándole un quantum completo en cada aparición.

## b. ¿Cuál sería la principal ventaja y desventaja de este esquema?
- Ventaja: Permite implementar una prioridad básica de forma simple, dándole más tiempo de procesamiento a los procesos críticos sin cambiar la estructura del algoritmo.

- Desventaja: Aumenta el overhead de gestión de la cola (es más compleja de limpiar al terminar el proceso) y puede causar inanición (starvation) de los procesos comunes si hay demasiados punteros repetidos.

## c. ¿Cómo modificaría el algoritmo Round Robin tradicional para lograr el mismo efecto que este algoritmo?
En lugar de duplicar punteros, modificaría el Round Robin para usar un quantum variable basado en la prioridad. Cada proceso mantiene un único puntero en la cola, pero cuando el dispatcher lo selecciona, le asigna una cuota de tiempo proporcional a su importancia (por ejemplo, 2*q). Esto logra el mismo efecto con un solo cambio de contexto y mantiene la cola limpia.

# 4. Se podría decir que el algoritmo de colas multinivel con realimentación beneficia en cierta medida a los procesos limitados por E/S ¿Por qué?
Sí, los beneficia ampliamente porque:

- Ráfagas cortas: Los procesos de E/S (I/O bound) usan el procesador por períodos muy breves y se bloquean rápido voluntariamente. Por esto, casi siempre terminan antes de que expire su quantum y nunca son penalizados ni bajados de cola.

- Prioridad alta: Al mantenerse siempre en las colas superiores (de máxima prioridad), el planificador los ejecuta de inmediato en cuanto vuelven a estar listos (Ready), desalojando si es necesario a los procesos largos de las colas inferiores. Esto les garantiza un excelente tiempo de respuesta.

# 5. Suponga cinco procesos que ingresan al sistema en los tiempos 0, 2, 3, 4 y 7, y que sus tiempos de servicio (ejecución) son 15, 3, 2, 4 y 6, respectivamente.

## a. Represente en un diagrama de tiempo, los 5 procesos ejecutándose, utilizando los algoritmos FCFS, Round Robin y SJF no apropiativo. Utilice para el algoritmo de Round Robin un quantum igual al menor tiempo de servicio.
![Punto 5](punto_5_a.png)

## b. Calcule el tiempo de ejecución (desde que llega hasta que finaliza) de cada uno de los 5 procesos y luego el promedio de los mismos para los algoritmos mencionados.

- **FCFS**:
    - **A**: `15 - 0 = 15`
    - **B**: `18 - 2 = 16`
    - **C**: `20 - 3 = 17`
    - **D**: `24 - 4 = 20`
    - **E**: `30 - 7 = 23`
    - **Promedio**: `18.2`

- **SJF**:
    - **A**: `15 - 0 = 15`
    - **B**: `20 - 2 = 18`
    - **C**: `17 - 3 = 14`
    - **D**: `24 - 4 = 20`
    - **E**: `30 - 7 = 23`
    - **Promedio**: `18`

- **Round-Robin**:
    - **A**: `30 - 0 = 30`
    - **B**: `11 - 2 = 9`
    - **C**: `8 - 3 = 5`
    - **D**: `17 - 4 = 13`
    - **E**: `25 - 7 = 18`
    - **Promedio**: `15`

## c. Calcule el tiempo de espera de cada uno de los 5 procesos y luego el promedio de los mismos para los algoritmos mencionados

- **FCFS**:
    - **A**: `0`
    - **B**: `13`
    - **C**: `15`
    - **D**: `16`
    - **E**: `17`
    - **Promedio**: `12.2`

- **SJF**:
    - **A**: `0`
    - **B**: `15`
    - **C**: `12`
    - **D**: `16`
    - **E**: `17`
    - **Promedio**: `12`

- **Round-Robin**:
    - **A**: `15`
    - **B**: `6`
    - **C**: `3`
    - **D**: `9`
    - **E**: `12`
    - **Promedio**: `9`