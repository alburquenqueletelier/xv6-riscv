# Tarea 0 - Sistema Operativo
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

# Tarea 1 - getppid y getancestor
Se crean llamadas de sistemas para obtener el id del proceso padre `getppid` y otra función de sistema para obtener el id del proceso actual, hijo o nieto `getancestor`

**IMPORTANTE: se asume que ya tiene instalado xv6 y qemu en su ordenador. De no ser así favor revisar el inciso Tarea 0**

## Conocimientos y metodología
Xv6 Riscv tiene una arquitectura que separa las funciones de usuarios de las del kernel. En concreto usa tres separaciones: machine mode, supervisor mode, and user mode. ([xv6 book, MIT](https://pdos.csail.mit.edu/6.828/2020/xv6/book-riscv-rev1.pdf)).

Machine mode tiene todos los privilegios, y según la documentación de xv6 solo se usa para unas pocas tareas y luego se ingresa al supervisor mode. Para efectos de la clase, llamaremos a este modo el `kernel mode`. 

Para lograr el objetivo, se debe crear la system call y la función de usuario que la usará. Esto se logra al seguir los siguientes pasos para cada función:

1. Definir la función en kernel/sysproc.c 
2. Agregar el prototipo para generar la relación que permite mantener la lógica de las syscalls en kernel/syscall.c
3. Agregar el prototipo al arreglo que mapea los n° de las syscalls a la función que maneja las syscalls en kernel/syscall.c
4. Agregar el prototipo a la tabla con las syscalls en kernel/syscall.h
5. Agregar la función de usuario que usará la función de sistema en user/user.h
6. Agregar la entrada de la función en user/usys.pl

Se crea un script `user/yosoytupadre.c` que consume ambas funciones para testear.

Una vez completado los pasos anterior con cada función más el script de testeo, se debe compilar el proyecto. Antes de hacerlo, se debe asegurar de agregar el archivo de ejemplo `yosoytupadre.c` en el archivo `Makefile`

## Ejecución
1. En la raíz del proyecto ejecute `make`
2. Luego corra el os con `make qemu`
3. Pruebe el script ejecutando `yosoytupadre`

