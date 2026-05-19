# Investigue acerca del comando ps de Linux.

## a. ¿Para qué sirve éste comando? ¿De dónde viene su nombre?

- **Utilidad:** Sirve para informar el estado de los procesos que se están ejecutando actualmente en el sistema. Proporciona una "captura" de los procesos activos, mostrando datos como el ID de proceso (PID), el uso de CPU, la memoria, el usuario que lo lanzó y la terminal asociada.

- **Origen del nombre:** Proviene de las siglas en inglés "Process Status" (Estado de los Procesos).

## b. ¿Cuál es la sintaxis del comando?

```bash
ps [opciones]
```

Si se ejecuta sin ninguna opción mostrara una lista básica de los procesos en ejecución del
usuario actual.
Algunas opciones son: -e, -a, -ef.

##

El comando ps en Linux admite dos estilos de sintaxis principales:
- **Estilo de sintaxis de BSD:** En este estilo, las opciones se especifican sin el signo de guión ("-") antes de ellas.
Por ejemplo, para mostrar todos los procesos en ejecución en el sistema, se utiliza el
comando ps aux.
- **Estilo de sintaxis de UNIX System V:**
En este estilo, las opciones se especifican con el signo de guión ("-") antes de ellas.
Por ejemplo, para mostrar todos los procesos en ejecución en el sistema, se utiliza el
comando ps -ef.