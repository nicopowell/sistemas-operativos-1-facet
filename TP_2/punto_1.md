# Punto 1
## a. ¿Qué son las llamadas al sistema (system call)?
Las llamadas al sistema son rutinas o servicios provistos por el núcleo (kernel) del sistema operativo que funcionan como una interfaz entre los programas de usuario y el hardware. Se pueden entender como una capa de abstracción (denominada API) que permite a los programadores solicitar servicios complejos sin necesidad de conocer los detalles técnicos profundos de cómo funciona el hardware.

## b. ¿Cuál es su función principal en una computadora?
Su función principal es permitir que los programas de usuario accedan de forma segura y controlada a los recursos del hardware que, por seguridad, no pueden manipular directamente.

## c. ¿Son accesibles al usuario? ¿Cómo es esta interacción?
Sí, son accesibles, pero no de forma directa sobre el hardware, sino a través de mecanismos específicos:
- **Interacción mediante API/Librerías:** El usuario (o más bien sus programas) interactúa con ellas mediante librerías de procedimientos (como libc en lenguaje C) o interfaces de programación como la API Win32 o POSIX. 
- **El mecanismo "Trap":** Cuando un programa necesita un servicio del SO, ejecuta una instrucción especial llamada trap (interrupción de programa).
- **Cambio de modo:** Esta instrucción transfiere el control del CPU al sistema operativo, cambiando el modo de ejecución de modo usuario a modo kernel, donde el SO analiza el pedido, ejecuta la tarea y devuelve el control al programa original. 
