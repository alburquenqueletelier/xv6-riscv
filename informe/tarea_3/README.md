# TIC312 - Sistema Operativo - Tarea 3

Esta tarea consiste en implementar dos syscalls en XV6 que permiten proteger páginas de memoria contra lectura (`mrdprotect`) y revertir dicha protección (`munrdprotect`). La implementación utiliza manipulación de PTEs (Page Table Entries) y manejo de traps a nivel de hardware para bloquear lecturas mientras se permite escritura.

## Alumnos

- Bryan Alburquenque
- Patricio Bonilla

## Profesor

- Cristian Fuentes

## Modificaciones Realizadas

### 1. **Definición del bit personalizado PTE_RDPROTECT**
- Se agregó `#define PTE_RDPROTECT (1L << 8)` en `kernel/riscv.h`.
- Este bit se utiliza para marcar páginas protegidas contra lectura.
- Usa el bit 8 de la PTE, que no es utilizado por el hardware RISC-V.
- Se implemento esto porque XV6 al bloquear el bit de lectura también lo hace para el de escritura, inhabilitando el acceso.

### 2. **Syscall mrdprotect(void *addr, int len)**
- Implementada en `kernel/vm.c`. (no es lo mejor, el ideal hubiese sido crear un archivo sysvm.c donde se crean las funciones de sistemas que el usuario puede invocar)
- Protege `len` páginas consecutivas a partir de `addr` contra lectura.
- Validaciones:
  - `len` debe ser mayor a 0.
  - `addr` debe estar alineada a página (múltiplo de `PGSIZE`).
  - La región debe estar dentro del espacio de usuario del proceso.
- Para cada página:
  - Marca con `PTE_RDPROTECT`.
  - Quita los permisos `PTE_R` y `PTE_W` para forzar page faults.
- Cambios en: `kernel/vm.c`, `kernel/syscall.c`, `kernel/syscall.h`, `kernel/sysproc.c`, `user/usys.S`, `user/user.h`.

### 3. **Syscall munrdprotect(void *addr, int len)**
- Implementada en `kernel/vm.c`.
- Revierte la protección de `len` páginas consecutivas a partir de `addr`.
- Validaciones idénticas a `mrdprotect`.
- Para cada página:
  - Restaura los permisos `PTE_R` y `PTE_W`.
  - Quita la marca `PTE_RDPROTECT`.
- Cambios en los mismos archivos que `mrdprotect`.

### 4. **Manejo de traps en usertrap()**
- Modificado en `kernel/trap.c`.
- Detecta page faults de lectura (scause 15) y escritura (scause 13).
- Si la página tiene `PTE_RDPROTECT`:
  - **Escritura (scause 13)**: Permite temporalmente agregando `PTE_W`, hace flush del TLB con `sfence_vma()`, y reinicia la instrucción.
  - **Lectura (scause 15)**: Imprime mensaje de bloqueo y mata el proceso con `setkilled(p)`.
- Si no es página protegida, intenta lazy allocation con `vmfault()` como antes.
- Se preserva toda la lógica existente de page faults.

### 5. **Función sfence_vma()**
- Ya existente en `kernel/riscv.h`.
- Hace flush del TLB (Translation Lookaside Buffer) para que los cambios en las PTEs tengan efecto inmediato.

## Programa de Prueba

Se inserta el programa `user/rdprotect_test.c` brindado en el enunciado que:
- Reserva una página de memoria con `sbrk(4096)`.
- Escribe un valor inicial en la página.
- Llama a `mrdprotect(addr, 1)` para proteger contra lectura.
- Intenta escribir en la página (debería funcionar).
- Intenta leer de la página (debería provocar que el proceso muera).
- Intenta revertir la protección con `munrdprotect()` (nunca se ejecuta porque el proceso muere antes).

## Syscalls implementadas

- `mrdprotect(void *addr, int len)` — Protege páginas contra lectura.
- `munrdprotect(void *addr, int len)` — Revierte la protección contra lectura.

## Archivos modificados y creados

- `kernel/riscv.h` — Definición de `PTE_RDPROTECT`.
- `kernel/vm.c` — Implementación de `sys_mrdprotect()` y `sys_munrdprotect()`.
- `kernel/trap.c` — Manejo de page faults para páginas protegidas.
- `kernel/syscall.c`, `kernel/syscall.h` — Registro de las nuevas syscalls.
- `kernel/defs.h` — Declaraciones de funciones.
- `user/usys.S`, `user/user.h` — Wrappers para las syscalls en espacio de usuario.
- `user/rdprotect_test.c` — Programa de prueba.
- `Makefile` — Agregado `$U/_rdprotect_test\` a `UPROGS`.

## Ejecución

1. Compilar con `make`
2. Levantar emulador qemu con `make qemu`
3. Ejecutar `rdprotect_test`

### Salida esperada:
```
$ rdprotect_test
usertrap(): lectura bloqueada pid=4
$ 
```

El proceso muere al intentar leer la página protegida, lo cual demuestra que la protección funciona correctamente.

## Consideraciones técnicas

### Limitaciones de RISC-V
En RISC-V, no es posible tener escritura sin lectura a nivel de hardware (combinación `PTE_W=1, PTE_R=0` es inválida). Por eso:
- Se quitan ambos permisos (`PTE_R` y `PTE_W`).
- Se maneja el trap de escritura en `usertrap()` para permitir escrituras temporalmente.
- Las lecturas provocan que el proceso muera.

### Manejo de page faults
- Se verifica primero si es página protegida con `PTE_RDPROTECT`.
- Si no, se intenta lazy allocation con `vmfault()` (preserva funcionalidad existente).
- Se usa `PGROUNDDOWN(va)` para alinear la dirección virtual al inicio de la página.

### Flush del TLB
- Después de modificar una PTE, se llama a `sfence_vma()` para invalidar el TLB.
- Esto asegura que el hardware use los nuevos permisos inmediatamente.

### Robustez
- Todas las validaciones de parámetros se realizan antes de modificar las PTEs.
- Si una página no existe o no es válida, la syscall retorna `-1`.
- El proceso no puede proteger memoria fuera de su espacio de direcciones.

## Posibles mejoras

- Implementar un mecanismo más sofisticado para restaurar `PTE_W` después de cada escritura (actualmente se deja con escritura hasta que termine el trap).
- Agregar una syscall para consultar si una página está protegida.
- Implementar protección granular por instrucción (más complejo, requeriría emular la instrucción de lectura).
