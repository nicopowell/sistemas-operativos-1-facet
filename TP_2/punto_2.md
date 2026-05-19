# 2. Investigue qué es el estándar POSIX. ¿De dónde viene su nombre?
POSIX es el acrónimo de Portable Operating System Interface (Interfaz de Sistema Operativo Portátil). Es una familia de estándares definidos por la IEEE para garantizar la compatibilidad entre distintos sistemas operativos. 

El nombre fue sugerido por Richard Stallman. La "X" al final se añadió para darle ese "toque" de herencia de Unix, que es la base de todo este ecosistema.

## a. ¿Cuál es la motivación para su creación?
La principal motivación fue la portabilidad de las aplicaciones. En los años 80, había tantas versiones de Unix que un programa escrito para una no funcionaba en otra. POSIX se creó para definir un conjunto de reglas (interfaces) para que un desarrollador pudiera escribir su código una sola vez y que este compilara y corriera en cualquier sistema que cumpliera el estándar.

## b. ¿Cuál es el sistema operativo utilizado como base? ¿Por qué?
El sistema base es Unix. Se eligió porque era el sistema más avanzado y difundido en entornos académicos y profesionales en ese momento, y porque su diseño basado en archivos y procesos era ideal para crear una abstracción clara entre el programador y el hardware.

## c. Enumere las partes que componen el estándar.
Aunque ha evolucionado mucho, originalmente se dividía en áreas fundamentales:
- Servicios de Sistema: Gestión de procesos, señales, excepciones y temporizadores.
- Interfaces de E/S: Definición de cómo leer, escribir y controlar archivos y directorios (como open, read, write). 
- Shell y Utilidades: Definición de los comandos básicos de la terminal y el lenguaje de scripting.
- Hilos (Threads): Conocido como Pthreads, para la ejecución multihilo.
