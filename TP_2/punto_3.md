# Punto 3: El comando strace de Linux

## a. ¿Para qué sirve este comando? ¿De dónde viene su nombre?
- **Propósito:** Es una herramienta de diagnóstico, depuración e instrucción. Su función principal es rastrear las llamadas al sistema (syscalls) y las señales que un proceso recibe o envía. Es ideal para entender por qué un programa falla (por ejemplo, si intenta abrir un archivo que no existe o si no tiene permisos).
- **Origen del nombre:** Su nombre proviene de la contracción de "System trace" (rastro del sistema). 

## b. ¿Cuál es la sintaxis del comando?
La sintaxis básica es bastante directa:

```bash
strace [opciones] comando [argumentos]
```

También se puede usar para "engancharse" a un proceso que ya está corriendo:

```bash
strace [opciones] -p PID
```

## c. Detalle las opciones -a, -e, -o, -p, -s.

| Opción | Descripción técnica |
| ------ | -------- |
| -a     | Alineación de columnas: Permite especificar en qué columna se deben alinear los valores de retorno de las llamadas (por defecto es la 40).  |
| -e     | Filtro por expresión: Permite rastrear solo ciertas syscalls específicas (ej: `-e trace=open`,close solo muestra aperturas y cierres de archivos).  |
| -o     | Salida a archivo: Redirige todo el rastro a un archivo de texto en lugar de mostrarlo por la terminal (útil para logs largos).  |
| -p     | Adjuntar a proceso: Permite monitorear un proceso que ya está en ejecución indicando su identificador de proceso (PID).  |
| -s     | Tamaño de cadena: Define el tamaño máximo de los strings que se muestran (por defecto corta los nombres largos o datos en 32 caracteres).  |