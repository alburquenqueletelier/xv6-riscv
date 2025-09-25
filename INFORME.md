# TIC312 - Sistema Operativo
Este es un informe que aborda todas las tareas relacionadas a la asginatura Sistema Operativo de la UAI acorde a la planificación.

# Index
- [TIC312 - Sistema Operativo](#tic312---sistema-operativo)
- [Index](#index)
- [Tarea 0 - Instalación y ejecución de xv6](#tarea-0---instalación-y-ejecución-de-xv6)
  - [Requerimientos](#requerimientos)
  - [1. Instalar dependencias necesarias](#1-instalar-dependencias-necesarias)
  - [2. Clonar los repositorios](#2-clonar-los-repositorios)
  - [3. Instalar la toolchain RISC-V](#3-instalar-la-toolchain-risc-v)
  - [4. Compilar xv6-riscv](#4-compilar-xv6-riscv)
  - [5. Ejecutar xv6-riscv con QEMU](#5-ejecutar-xv6-riscv-con-qemu)
- [Imágenes de ejecución](#imágenes-de-ejecución)
  - [Init qemu](#init-qemu)
  - [ls command](#ls-command)
  - [echo and cat command](#echo-and-cat-command)
- [Tarea 1 - Implementación de llamadas a sistemas](#tarea-1---implementación-de-llamadas-a-sistemas)
  - [Conocimientos y metodología](#conocimientos-y-metodología)
    - [Diagrama de Flujo de llamada de sistema en xv6](#diagrama-de-flujo-de-llamada-de-sistema-en-xv6)
    - [Archivos involucrados en una llamada de sistema](#archivos-involucrados-en-una-llamada-de-sistema)
  - [Ejecución](#ejecución)
    - [Ejemplo ejecución](#ejemplo-ejecución)
  - [Dificultades y resoluciones](#dificultades-y-resoluciones)

# Tarea 0 - Instalación y ejecución de xv6
Pasos para instalar y ejeutar xv6-riscv en Linux con Debian12

## Requerimientos
- Debian12
- qemu v10 o +
- xv6-riscv (y dependencias)
- riscv-gnu-toolchain (compilador)

## 1. Instalar dependencias necesarias

```bash
sudo apt update
sudo apt install -y git build-essential gcc-multilib gdb qemu-system-misc python3
```

## 2. Clonar los repositorios

```bash
# Clonar el repositorio de la toolchain RISC-V
git clone https://github.com/riscv/riscv-gnu-toolchain.git

# Clonar el repositorio de xv6-riscv
git clone https://github.com/mit-pdos/xv6-riscv.git
```

## 3. Instalar la toolchain RISC-V

Sigue las instrucciones del README, para este caso sería:

1. 
```bash
sudo apt-get install autoconf automake autotools-dev curl python3 python3-pip python3-tomli libmpc-dev libmpfr-dev libgmp-dev gawk build-essential bison flex texinfo gperf libtool patchutils bc zlib1g-dev libexpat-dev ninja-build git cmake libglib2.0-dev libslirp-dev
```

2. 
```bash
    # Esto supone que tienes arquitectura de 64-bit, para instalar otra ve el README
    ./configure --prefix=/opt/riscv
    make linux
```
**Nota: esto puede tardar varios minutos**


## 4. Compilar xv6-riscv

```bash
cd xv6-riscv
make
```

## 5. Ejecutar xv6-riscv con QEMU

```bash
make qemu
```

Esto iniciara una terminal de qemu corriendo xv6-riscv en tu terminal actual.

Para salir de qemu, presiona las teclas `ctrl + a` y luego `x` o abre otra terminal y elimina el proceso ej:

1. `ps -a`
2. Busca el id del proceso qemu y luego haz
`kill <id_proceso>` reemplaza <id_proceso> por el id

# Imágenes de ejecución

## Init qemu
![make qemu](lanzar_qemu_con_xv6.png)

## ls command
![ls](ls_command.png)

## echo and cat command
![echo and cat command](echo_and_cat.png)


# Tarea 1 - Implementación de llamadas a sistemas
Se crean llamadas de sistema para obtener el ID del proceso padre `getppid` y otra función de sistema para obtener el ID del proceso actual, hijo o nieto `getancestor`

getppid() -> función de sistema que al ser invocada retorna el ID del proceso padre de quien realizó la llamada.

getancestor(int value) -> función de sistema que al ser invocada con un parámetro entero retorna el ID del proceso según la siguiente regla:
- 0: retorna el PID del proceso que hizo la invocación
- 1: retorna el PID del proceso padre de quien hizo la invocación
- 2: retorna el PID del proceso abuelo de quien hizo la invocación

Retorna -1 en caso de ingresar un valor distinto de los anteriores o que el proceso no cuente con el pariente correspondiente.

**IMPORTANTE: se asume que ya tiene instalado xv6 y QEMU en su ordenador. De no ser así, favor revisar el inciso Tarea 0**

## Conocimientos y metodología
Xv6 RISC-V tiene una arquitectura que separa las funciones de usuario de las del kernel. En concreto, usa tres separaciones: machine mode, supervisor mode y user mode. ([xv6 book, MIT](https://pdos.csail.mit.edu/6.828/2020/xv6/book-riscv-rev1.pdf)).

Machine mode tiene todos los privilegios, y según la documentación de xv6 solo se usa para unas pocas tareas y luego se ingresa al supervisor mode. Para efectos de la clase, llamaremos a este modo el `kernel mode`. 

Las llamadas de sistema (syscalls) son el mecanismo que permite a los programas de usuario solicitar servicios al kernel, como acceder a archivos, crear procesos o comunicarse con otros procesos. En xv6, cada syscall tiene un número único y está asociada a una función en el kernel que implementa la lógica correspondiente. ([xv6 book, MIT](https://pdos.csail.mit.edu/6.828/2020/xv6/book-riscv-rev1.pdf)).

### Diagrama de Flujo de llamada de sistema en xv6

```mermaid
graph TD
    A[Programa de usuario llama función (ej. getppid())] --> B[Stub generado en usys.pl]
    B --> C[Transición al kernel (trap)]
    C --> D[syscall.c: Mapeo número de syscall a función]
    D --> E[sysproc.c: Ejecución de la lógica de la syscall]
    E --> F[Retorno del resultado al usuario]
```

### Archivos involucrados en una llamada de sistema

| Archivo                | Rol en la llamada de sistema                                                                                   |
|------------------------|---------------------------------------------------------------------------------------------------------------|
| `user/user.h`          | Declara el prototipo de la función de usuario que invoca la syscall (ej. `int getppid(void);`).               |
| `user/usys.pl`         | Genera el stub que permite al programa de usuario realizar la transición al kernel y pasar argumentos.         |
| `kernel/syscall.h`     | Define los números únicos de cada syscall (ej. `#define SYS_getppid 22`).                                     |
| `kernel/syscall.c`     | Declara el prototipo de la función del kernel y la mapea en el arreglo de syscalls según su número.            |
| `kernel/sysproc.c`     | Implementa la lógica de la función de sistema (ej. `uint64 sys_getppid(void)`).                               |
| `user/yosoytupadre.c`  | Script de usuario para probar las nuevas llamadas de sistema implementadas.                                    |
| `Makefile`             | Incluye el script de usuario en la lista de programas a compilar y empaquetar en el sistema operativo.         |


Para lograr el objetivo, se debe crear la system call y la función de usuario que la usará. Xv6 ya cuenta con algunas librerías que contienen funciones y tipados que facilitan la implementación. Siga los siguientes pasos por cada función de sistema que desea agregar:

1. Definir la función en kernel/sysproc.c 
```c
/**
 * kernel/sysproc.c
 * Ejemplo para getppid
 * 
 * Código previo ...
 */
uint64
sys_getppid(void)
{
  return myproc()->parent->pid;
}
 /** 
  * Más código
 */
```
2. Agregar el prototipo para generar la relación que permite mantener la lógica de las syscalls en kernel/syscall.c
```c
/**
 * kernel/syscall.c
 * Ejemplo para getppid
 * 
 * Código previo ...
 */
extern uint64 sys_getppid(void);
 /** 
  * Más código
 */
```
3. Agregar el prototipo al arreglo que mapea los n° de las syscalls a la función que maneja las syscalls en kernel/syscall.c
```c
// Lo mismo que antes
static uint64 (*syscalls[])(void) = {
// otras llamadas de sistemas
[SYS_getppid] sys_getppid,
// otras llamadas de sistemas
};
```
4. Agregar el prototipo a la tabla con las syscalls en kernel/syscall.h
```h
// otras llamadas de sistemas
#define SYS_getppid 22 // cambiar el n° si es que está repetido
```
5. Agregar la función de usuario que usará la función de sistema en user/user.h
```c
// System calls
// otras llamadas de sistemas
int getppid(void);
/** 
 * Más código
*/
```
6. Agregar la entrada de la función en user/usys.pl
```pl
# Código previo
entry("getppid");
```
7. Crear un script `user/yosoytupadre.c` que consume ambas funciones para testear.
```c
#include "kernel/types.h"
#include "user/user.h"

int main()
{

    printf("========================getppid============================\n");
    int pid = fork();

    if (pid > 0)
    {
        pid = wait((int *)0);
        printf("Hijo listo, padre saliendo...\n");
    }
    else if (pid == 0)
    {
        int childId = getpid();
        printf("Hola, soy el proceso hijo con id: %d\n", childId);
        int parentId = getppid();
        printf("Mi padre es: %d\n", parentId);
        exit(0);
    }
    else
    {
        printf("Error en el fork\n");
    }

    printf("=========================getancestor===========================\n");

    int pid2 = fork();
    if (pid2 > 0)
    {
        pid2 = wait((int *)0);
        printf("Hijo listo, padre principal saliendo...\n");
    }
    else if (pid2 == 0)
    {
        int pid3 = fork();

        if (pid3 > 0)
        {
            pid3 = wait((int *)0);
            printf("Hijo listo, padre id: %d saliendo...\n", pid3);
        }
        else if (pid3 == 0)
        {
            int abuelo = getancestor(2);
            int padre = getancestor(1);
            int yo = getancestor(0);
            printf("Hola, soy el nieto y mi pid es: %d \n", yo);
            printf("Mi padre es pid: %d \n", padre);
            printf("Mi abuelo es pid: %d \n", abuelo);
            exit(0);
        }
        else
        {
            printf("Error en el fork\n");
        }
    }
    else
    {
        printf("Error en el fork\n");
    }
    printf("====================================================\n");

    return 0;
}
```

Una vez completado los pasos anterior con cada función más el script de testeo, se debe compilar el proyecto. Antes de hacerlo, se debe asegurar de agregar el archivo de ejemplo `yosoytupadre.c` en el archivo `Makefile`
```bash
#Makefile
UPROGS=\
	# otros scripts
	$U/_yosoytupadre\
```

## Ejecución
1. En la raíz del proyecto ejecute `make`
2. Luego corra el os con `make qemu`
3. Pruebe el script ejecutando `yosoytupadre`

**Recordatorio: para salir de qemu usar `ctrl + a` y luego `x`**

### Ejemplo ejecución

![yosoytupadre logs](yosoytupadre_logs.png)

## Dificultades y resoluciones

1. Entender la arquitectura: las llamadas de sistema por parte de los usuarios fue difícil de entender dado que se utiliza un stub en assembly. No obstante, existe el archivo `usys.pl` que facilita la traducción.
2. Definir la llamada de sistema: si bien existen herramientas en `proc.c` previamente incluidas, se podría resolver la tarea agregando las funcionalidades en este archivo. Sin embargo, esto rompería la arquitectura del sistema operativo, ya que:
    - Cada archivo en xv6 tiene una responsabilidad específica. `proc.c` está destinado a la gestión de procesos y no a la definición de llamadas de sistema.
    - Las llamadas de sistema deben implementarse en archivos como `sysproc.c`, que están diseñados para contener la lógica de las syscalls, manteniendo así la separación de responsabilidades y facilitando el mantenimiento del código.
    - Si se mezclan funcionalidades, se dificulta la comprensión, el debug y la escalabilidad del sistema.
Por lo tanto, es recomendable seguir la arquitectura propuesta y definir las nuevas llamadas de sistema en los archivos correspondientes. Para entender esto fueron clave el hint de la tarea indicando buscar la función `getpid` en el proyecto, junto con el libro de xv6 y una IA para sintetizar todo el flujo.
