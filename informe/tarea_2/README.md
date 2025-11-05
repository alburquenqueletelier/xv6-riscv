
# TIC312 - Sistema Operativo - Tarea 2

Esta tarea consiste en reemplazar el planificador Round-Robin de XV6 por un sistema de Lottery Scheduling (planificación por lotería), donde la fracción de CPU que recibe cada proceso es proporcional a la cantidad de “tickets” que posee.

## Alumnos

- Bryan Alburquenque
- Patricio Bonilla

## Profesor

- Cristian Fuentes

## Modificaciones Realizadas

1. **Campo tickets en cada proceso**
	- Se agregó `int tickets;` a la estructura `proc`.
	- Todos los procesos se inicializan con `tickets = 100` (mínimo 1).

2. **Syscall settickets(int n)**
	- Permite modificar la cantidad de tickets de un proceso.
	- Si `n < 1`, se asigna automáticamente 1.
	- Cambios implementados en: `sysproc.c`, `syscall.c`, `syscall.h`, `usys.S`, `user.h`, `proc.c`, `proc.h`.

3. **Selección de proceso por lotería**
	- En `scheduler()`, se calcula el total de tickets de procesos RUNNABLE.
	- Se genera un número aleatorio en `[1, total]` usando un algoritmo de congruencia lineal (`kernel/rand.c`).
	- Se recorre la lista de procesos acumulando tickets hasta seleccionar el proceso ganador.
	- Se ejecuta el proceso seleccionado.

4. **Contabilidad y monitoreo**
	- Se agregó el campo `run_slices` en la estructura `proc` para contar cuántas veces fue elegido el proceso.
	- Este valor se incrementa cada vez que el proceso entra en estado RUNNING.
	- Se imprime esta información durante las pruebas para verificar la proporcionalidad entre tickets y uso de CPU.
	- Se agregó la syscall `getrunslices` para consultar este valor desde espacio de usuario.

5. **Robustez**
	- Todos los procesos RUNNABLE tienen al menos un ticket.
	- Si `total == 0`, el scheduler continúa al siguiente ciclo sin bloquearse.

## Programa de Prueba

Se creó el programa `user/demo.c` que:
- Crea N procesos indicados por el usuario al invocar la función usando `fork()`. Si no se indica N° procesos, se crean 10 por defecto.
- Asigna tickets distintos a cada proceso con `settickets(50 * (i + 1))`.
- Utiliza una `pause` para asegurar la creación de todos los hijos antes de continuar.
- Aplica un `lock_pipe` en la sección crítica (terminal) para imprimir resultados de manera ordenada.

## Syscalls implementadas

- `settickets(int n)` — Modifica la cantidad de tickets del proceso.
- `getrunslices()` — Devuelve la cantidad de veces que el proceso fue elegido por el scheduler.

## Archivos modificados y creados

- Estructura `proc` en `proc.h` y `proc.c` (campos `tickets` y `run_slices`).
- Planificador en `proc.c` (`scheduler` modificado para lottery).
- Algoritmo de números aleatorios en `kernel/rand.c`.
- Syscalls en `sysproc.c`, `syscall.c`, `syscall.h`, `usys.S`, `user.h`.
- Programa de prueba en `user/demo.c`.

## Ejecución

1. Compilar con `make`
2. Compilar y levantar emulador qemu con `make qemu`
3. Ejecutar `demo <numero_procesos>` ej: `demo 12`

## Consideraciones y posibles mejoras

### Pseudo aleatoriedad
El algoritmo descrito en rand.c es pseudo aleatorio. Notar que al ejecutar la primera vez después de que inicia qemu, sin ejecutar nada adicional, genera el mismo resultado. Esto se debe a la forma en como se calcúla el ticket ya que usa la función congruencia lineal, la cual no es más que aplicar a una semilla una pendiente, sumar una constante y aplicar el modulo de ese resultado por el total de tickets. A todo eso se le suma 1 y así se obtiene el ticket aleatorio entre [1, total_tickets]. 

### Pause y lock
Se decide implementar una pausa al momento de crear los procesos hijos ya que es uno de los métodos más fácil de implementar pero no es el óptimo porque se desperdicia capacidad `CPU` (bussy waiting) cada vez que sale elegido un proceso que no es el que tiene capturada la sección crítica (la terminal). Esto se puede apreciar en el `run_slices` donde es normal ver que este valor es considerablemente grande cuando están compitiendo por imprimir todos los hijos, y a medida que van terminando se puede ver que los últimos procesos disminuyen ese valor. 


