# Sistemas Operativos - Evaluación de Producto U02

## 1. Información general

- Universidad Nacional Jorge Basadre Grohmann
- Escuela Profesional de Ingeniería en Informática y Sistemas
- Asignatura: Sistemas Operativos
- Ciclo: VI
- Semestre: 2026-II

## 2. Integrantes

| Integrante | Responsabilidad |
|---|---|
| Alison Khiara Flores Hallasi | Gestión de memoria |
| Patricia Mireya Aduvire Huanca | Gestión y planificación de procesos |
| Alexandra Valeria Choque Onofre | Gestión de archivos y entrada/salida |

## 3. Descripción del proyecto

El proyecto consiste en analizar y ampliar las funcionalidades
del sistema operativo educativo xv6 para la arquitectura RISC-V,
aplicando los conocimientos de gestión de memoria, planificación
de procesos, gestión de archivos, entrada/salida, seguridad
y protección.

## 4. Identificación del código fuente original

El proyecto utiliza como base el sistema operativo educativo
xv6 desarrollado por el Massachusetts Institute of Technology
(MIT).

### Repositorio oficial

https://github.com/mit-pdos/xv6-riscv

### Commit original de referencia

`fa2ddcb7ca87a77af579380a6eafd5aff163b44f`

### Commit base del repositorio grupal

`37e3dc35a6dcd79b8ee4e6ad470048de1129872b`

### Verificación del código fuente

Se compararon ambas revisiones mediante los siguientes comandos:

```bash

git fetch https://github.com/mit-pdos/xv6-riscv.git riscv
git diff --name-status fa2ddcb7 37e3dc3
git diff --stat fa2ddcb7 37e3dc3 -- kernel user mkfs Makefile
```

La comparación permitió comprobar que los directorios kernel,
user, mkfs y el archivo Makefile presentan contenidos idénticos.

La única diferencia identificada corresponde a la ausencia
del archivo .github/workflows/test.yml en la revisión base
del repositorio grupal.

## 5. Requisitos de software

- Ubuntu 24.04 LTS o entorno compatible.
- Git.
- GNU Make.
- GCC para RISC-V.
- QEMU 7.2 o superior.
- GDB Multiarch.

### Instalación de herramientas

```bash
sudo apt update
sudo apt install git build-essential gdb-multiarch \
qemu-system-misc gcc-riscv64-linux-gnu \
binutils-riscv64-linux-gnu bc
```

## 6. Compilación y ejecución

### Clonar el repositorio

```bash
git clone https://github.com/achoqueo/xv6-riscv-so-2026-II.git
cd xv6-riscv-so-2026-II
```

### Compilar el sistema operativo

```bash
make
```

### Ejecutar xv6

```bash
make qemu
```

### Salir del emulador

Presionar Ctrl + A y posteriormente X.

También se puede acceder al monitor de QEMU mediante
Ctrl + A, seguido de C, y ejecutar quit.

## 7. Funcionalidades

### 7.1. Gestión de memoria

| Comando | Descripción |
|---|---|
| meminfo | Consulta las estadísticas de memoria física y virtual. |
| memtest | Realiza pruebas de asignación, escritura, liberación y validación de memoria. |

Ejecutar dentro de xv6:

```bash
meminfo
```

```bash
memtest
```

#### Documentación técnica

La descripción de la implementación, los experimentos
realizados, las evidencias de funcionamiento y el análisis
de resultados se encuentran disponibles en el siguiente
documento:

[Documentación de gestión de memoria](docs/memoria/memoria.md)


### 7.2. Gestión y planificación de procesos

Este módulo permite consultar información de los procesos
y analizar el comportamiento del planificador de xv6
mediante la ejecución de procesos concurrentes.

| Comando | Descripción |
|---|---|
| psinfo | Muestra el identificador, nombre, estado y cantidad de despachos de los procesos. |
| cpuwork | Ejecuta tres procesos hijos con una carga de trabajo computacional y registra los tiempos y despachos. |
| psinfotest | Realiza pruebas de seguridad y validación de parámetros de la llamada al sistema psinfo. |

#### Ejecución de los programas

Ejecutar los siguientes comandos dentro de xv6.

```bash
psinfo
cpuwork
psinfotest
```

#### Experimentación con diferentes cantidades de procesadores

Desde la terminal de Ubuntu, iniciar xv6 con un procesador.

```bash
make qemu CPUS=1
```

Ejecutar dentro de xv6.

```bash
cpuwork
cpuwork
cpuwork
```

Salir del emulador e iniciar nuevamente xv6 con tres procesadores.

```bash
make qemu CPUS=3
```

Ejecutar nuevamente dentro de xv6.

```bash
cpuwork
cpuwork
cpuwork
```

Comparar los tiempos registrados en ticks y la cantidad de
despachos de los procesos en ambas configuraciones.

Los tiempos pueden variar entre ejecuciones. Un registro de
cero ticks indica que el contador consultado no avanzó durante
el intervalo medido.

### 7.3. Gestión de archivos y entrada/salida

Este módulo permite consultar los atributos de los archivos
y experimentar con operaciones de lectura y escritura
utilizando diferentes tamaños de búfer.

| Comando | Descripción |
|---|---|
| fileinfo | Consulta los atributos de un archivo y estima la cantidad de bloques de datos utilizados. |
| iotest | Compara las operaciones de lectura y escritura utilizando diferentes tamaños de búfer. |

#### Consulta de información de archivos

Ejecutar dentro de xv6.

```bash
fileinfo README
```

El programa muestra el tipo de archivo, número de inodo,
tamaño en bytes, cantidad de enlaces, tamaño de bloque
y cantidad estimada de bloques de datos.

#### Creación y consulta de un archivo

```bash
echo Sistemas Operativos > datos.txt
fileinfo datos.txt
```

#### Experimentación de entrada y salida

```bash
iotest
```

El programa realiza operaciones de escritura y lectura
sobre un archivo temporal de 4096 bytes, utilizando
búferes de 1, 128 y 1024 bytes.

Se registra la cantidad de llamadas de lectura y escritura,
así como el tiempo transcurrido en ticks para cada tamaño
de búfer.

## 8. Licencia y autoría

El presente proyecto conserva la licencia y los avisos
de autoría del código fuente original de xv6.

Consultar el archivo LICENSE del repositorio.
