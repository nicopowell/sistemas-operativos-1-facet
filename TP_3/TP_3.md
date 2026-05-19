# 1. En la figura se muestran los estados que puede tener un proceso en el sistema.

## a. Enuncie las causas de las transiciones 1, 2, 3 y 4.

- **1.**: Ocurre cuando los recursos que estaba esperando ese proceso ya estan disponibles

- **2.**: Ocurre cuando el planificador selecciona el proceso para que haga uso del CPU

- **3.**: Cuando el planificador selecciona otro proceso para darle uso del CPU

- **4.**: Cuando el proceso que se esta ejecutando necesita un recurso en especifico

## b. ¿Podrían existir algunas circunstancias que provoquen las transiciones 5 y 6? Explique para cada caso, porqué sí o porqué no.
- **5.**: No es posible, ya que este ya tiene todos los recursos que necesita para su ejecucion

- **6.**: Esta si bien es posible, no debe suceder, ya que si esta transición ocurre perderiamos el control de la fila de ejecución.

# 2. Algunos sistemas operativos, como UNIX System V, pueden llevar un proceso completo de memoria primaria a disco (swap out), y de disco a memoria primaria (swap in). También un usuario puede suspender su proceso en ejecución, el que es enviado directamente a disco. Estas acciones son llevadas a cabo por el proceso “swapper”

## a. Dibuje un diagrama de todos los estados por los que puede evolucionar un proceso en el sistema. Incluya los estados que puede tener cuando ocurren las acciones mencionadas y, además, los estados “nuevo” y “terminado”.

![Diagrama de estados en Unix](diagrama_estados_unix.png)

# 3. Describa los pasos que debe realizar el sistema operativo cuando un proceso termina por cualquiera de las razones estudiadas en la teoría.

- Detener la ejecución: El proceso se marca como Saliente o Zombie y el planificador deja de asignarle tiempo de CPU.

- Liberar recursos: El SO consulta sus tablas para cerrar archivos abiertos y liberar dispositivos de Entrada/Salida que el proceso tenía asignados.

- Desasignar memoria: Se libera el espacio en memoria principal (RAM) y secundaria (swap) que ocupaba la imagen del proceso.

- Notificar al padre: El SO mantiene el PCB mínimamente para que el proceso padre pueda recolectar el código de salida y estadísticas de uso.

- Reasignar huérfanos: Si el proceso tenía hijos, estos pasan a depender de un proceso raíz (como init) para asegurar su correcta gestión posterior.

- Destrucción del PCB: Una vez cumplidos los pasos anteriores, se elimina la entrada del proceso en la tabla de procesos, borrando su rastro definitivo del sistema.

# 4. Considerando el diagrama de estado de UNIX System V:

## a. Muestre los estados por los que puede transitar un proceso en los siguientes escenarios:

### a1. Un proceso está ejecutando e invoca un “system call” que abre un archivo.
Ejecutando en usuario --> Ejecutando en kernel --> Dormido en memoria

### a2. Un proceso está ejecutando y referencia una página que está en memoria secundaria. Luego el proceso es “swapped out”.
Ejecutando en usuario --> Ejecutando en kernel --> Dormido en memoria --> Dormido en swap

### a3. Un proceso se encuentra dormido en memoria, pero recibe una señal de que debe continuar su ejecución.
Dormido en memoria --> Listo para ejecutar en memoria --> Ejecutando en nucleo --> Ejecutando en usuario

### a4. Un proceso se encuentra dormido en swap y es despertado.
Dormido en swap --> Listo para ejecutar en Swap

### a5. Un proceso ejecutando en modo usuario recibe una interrupción de hardware (por ejemplo, del reloj).
Ejecutando en usuario --> Ejecutando en kernel --> Expulsado -->

### a6. Un proceso es creado pero no hay suficiente memoria disponible en RAM.
Creado --> Listo para ejecutar en swap

## b. En algunos textos se muestra el estado “Kernel running” con un lazo cerrado producido por una interrupción, como se muestra en la figura ¿En qué casos ocurre este retorno al mismo estado?
Tal situación ocurre cuando el sistema realiza un cambio de modo pero no un cambio de proceso. Los casos principales son:
1. Interrupciones anidadas: El núcleo atiende una interrupción de mayor prioridad mientras ya procesaba otra anterior.
2. Interrupción durante una llamada al sistema: Se produce un evento de hardware mientras el proceso ya estaba en modo núcleo realizando una tarea del sistema.
3. Manejo de eventos que no requieren replanificación: Cuando el SO determina que, tras atender la interrupción, el proceso actual debe seguir usando la CPU de inmediato sin pasar por la cola de listos.