# TIC312 - Sistema Operativo
Este es un informe que aborda todas las tareas relacionadas a la asginatura Sistema Operativo de la UAI acorde a la planificación.

# Alumnos
- Bryan Alburquenque
- Patricio Bonilla

# Profesor
- Cristian Fuentes

# Index
- [TIC312 - Sistema Operativo](#tic312---sistema-operativo)
- [Alumnos](#alumnos)
- [Profesor](#profesor)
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
