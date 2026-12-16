# Entregable 1: Inspección de la memoria

## 1. Datos generales

- Responsable: Alison Khiara Flores Hallasi
- Asignatura: Sistemas Operativos
- Unidad: II
- Semestre: 2026-II
- Rama: feat/gestion-memoria

### Identificación de la versión original de xv6

Se verificó la correspondencia entre el código fuente
original del MIT y la versión base del repositorio grupal.

- Commit original del MIT:
  `fa2ddcb7ca87a77af579380a6eafd5aff163b44f`

- Commit base del repositorio grupal:
  `37e3dc35a6dcd79b8ee4e6ad470048de1129872b`

La comparación permitió comprobar que los directorios
kernel, user, mkfs y el archivo Makefile presentan
contenidos idénticos.

**Evidencia 0. Verificación de la versión original de xv6.**

![Verificación de la versión de xv6](evidencias/05_version_xv6.png)



## 2. Objetivo

Analizar el funcionamiento de la gestión de memoria física y
virtual en el sistema operativo xv6 mediante la implementación
de una llamada al sistema y programas de usuario que permitan
consultar la disponibilidad de marcos de página, experimentar
con la asignación y liberación de memoria y comprobar los
mecanismos de seguridad y protección.

## 3. Fundamento teórico

### 3.1. Memoria física y virtual

La memoria física corresponde a la memoria RAM disponible
en el sistema, mientras que la memoria virtual representa
el espacio de direcciones que utiliza cada proceso durante
su ejecución.

En xv6, cada proceso dispone de una tabla de páginas que
permite establecer la correspondencia entre las direcciones
virtuales y las direcciones físicas.

### 3.2. Paginación y marcos de página

La paginación es un mecanismo de administración de memoria
que divide el espacio de direcciones virtuales en unidades
de tamaño fijo denominadas páginas.

La memoria física se divide en unidades del mismo tamaño
denominadas marcos de página.

En xv6, el tamaño de página está definido mediante la
constante PGSIZE, cuyo valor es de 4096 bytes, equivalente
a 4 KiB.

Las páginas de un proceso pueden almacenarse en marcos
físicos no contiguos.


### 3.3. Administración de memoria física en xv6

El sistema operativo xv6 administra los marcos de memoria
física disponibles mediante una lista enlazada denominada
`kmem.freelist`.

Cada elemento de la lista se representa mediante la
estructura `struct run`, que contiene un puntero hacia
el siguiente marco disponible.

Las principales funciones involucradas son:

- `kalloc()`: obtiene un marco de memoria física disponible.
- `kfree()`: devuelve un marco a la lista de memoria libre.
- `acquire()`: adquiere el bloqueo de una estructura compartida.
- `release()`: libera el bloqueo adquirido.

El acceso a la lista de marcos libres se protege mediante
`kmem.lock` para evitar modificaciones concurrentes durante
su recorrido.


## 4. Implementación

### 4.1. Archivos modificados

| Archivo | Descripción |
|---|---|
| `kernel/kalloc.c` | Implementación del conteo de marcos libres. |
| `kernel/defs.h` | Declaración de la función de conteo. |
| `kernel/meminfo.h` | Definición de la estructura de memoria. |
| `kernel/sysproc.c` | Implementación de la llamada al sistema. |
| `kernel/syscall.h` | Asignación del identificador 23. |
| `kernel/syscall.c` | Registro de la llamada al sistema. |
| `user/user.h` | Declaración de getmeminfo. |
| `user/usys.pl` | Generación de la interfaz de llamada al sistema. |
| `user/meminfo.c` | Consulta de estadísticas de memoria. |
| `user/memtest.c` | Experimentación y pruebas de seguridad. |
| `Makefile` | Incorporación de los programas de usuario. |


### 4.2. Conteo de marcos libres

Se implementó la función `contar_marcos_libres()` en el
archivo `kernel/kalloc.c`.

Esta función recorre la lista enlazada de marcos libres
mediante un puntero auxiliar y contabiliza cada elemento
sin modificar la estructura original.

```c
uint64
contar_marcos_libres(void)
{
  struct run *r;
  uint64 cantidad = 0;

  acquire(&kmem.lock);

  for (r = kmem.freelist; r != 0; r = r->next) {
    cantidad++;
  }

  release(&kmem.lock);

  return cantidad;
}
```

La complejidad temporal del recorrido es O(n), donde n
representa la cantidad de marcos libres.

### 4.3. Llamada al sistema getmeminfo

Se implementó una nueva llamada al sistema denominada
`getmeminfo`, identificada mediante el número 23.

Para almacenar la información obtenida se definió la
siguiente estructura:

```c
struct meminfo {
  uint64 tamPagina;
  uint64 marcosLibres;
  uint64 memoriaLibre;
  uint64 memoriaProceso;
};
```

Los valores se obtienen dinámicamente mediante las
siguientes instrucciones:

```c
info.tamPagina = PGSIZE;
info.marcosLibres = contar_marcos_libres();
info.memoriaLibre = info.marcosLibres * info.tamPagina;
info.memoriaProceso = p->sz;
```

La información se transfiere al espacio de usuario mediante
la función `copyout()`, utilizando la tabla de páginas del
proceso solicitante.

### 4.4. Comando meminfo

El comando `meminfo` permite consultar las estadísticas
de memoria física y virtual del sistema operativo.

Su ejecución se realiza desde la terminal de xv6:

```bash
meminfo
```

El comando muestra los siguientes indicadores:

- Tamaño de página en bytes.
- Cantidad de marcos libres.
- Memoria física libre en KiB.
- Tamaño de memoria virtual del proceso en bytes.

La memoria física libre se calcula mediante la expresión:

**Memoria libre = Marcos libres × Tamaño de página**

Para expresar el resultado en KiB se divide la cantidad
de bytes entre 1024.



### 4.5. Programa memtest

Se desarrolló el programa `memtest` para experimentar
con la asignación, utilización y liberación de memoria.

El procedimiento implementado comprende las siguientes
etapas:

1. Consultar el estado inicial de la memoria.
2. Calcular la cantidad de memoria solicitada.
3. Reservar memoria mediante `sbrk()`.
4. Consultar el estado posterior a la reserva.
5. Escribir y verificar datos en diferentes páginas.
6. Consultar el estado posterior a la escritura.
7. Liberar la memoria mediante `sbrk()` con un incremento negativo.
8. Comprobar la recuperación de los recursos.

Se realizaron dos experimentos con diferentes cantidades
de páginas.

| Experimento | Páginas | Bytes | KiB |
|---|---:|---:|---:|
| 1 | 4 | 16384 | 16 |
| 2 | 16 | 65536 | 64 |

La ejecución del programa se realiza mediante:

```bash
memtest
```

## 5. Experimentación y resultados

### 5.1. Inspección inicial de memoria

Se ejecutó el comando `meminfo` en dos oportunidades
para consultar el estado de la memoria administrada por xv6.

**Evidencia 1. Ejecución del comando meminfo.**

![Ejecución de meminfo](evidencias/01_meminfo.png)

#### Resultados obtenidos

| Indicador | Primera ejecución | Segunda ejecución |
|---|---:|---:|
| Tamaño de página (bytes) | 4096 | 4096 |
| Marcos libres | 32532 | 32532 |
| Memoria física libre (KiB) | 130128 | 130128 |
| Memoria virtual del proceso (bytes) | 16384 | 16384 |

#### Comprobación matemática

Memoria física libre = Marcos libres × Tamaño de página

Memoria física libre = 32532 × 4096

Memoria física libre = 133251072 bytes

Conversión a KiB = 133251072 / 1024

**Memoria física libre = 130128 KiB**

El resultado calculado coincide con el valor proporcionado
por el comando meminfo.

En ambas ejecuciones se obtuvieron los mismos valores,
lo cual evidencia estabilidad en las condiciones observadas
durante esta prueba.

### 5.2. Experimentación con cuatro páginas

En el primer experimento se solicitaron cuatro páginas
de memoria mediante la función `sbrk()`.

#### Cálculo previo

- Cantidad de páginas: 4
- Tamaño de página: 4096 bytes
- Memoria solicitada: 4 × 4096 = 16384 bytes
- Equivalencia: 16 KiB

**Evidencia 2. Asignación, escritura y liberación de cuatro páginas.**

![Experimento con cuatro páginas](evidencias/02_memtest_4.png)

#### Resultados obtenidos

| Indicador | Inicial | Reserva | Escritura | Liberación |
|---|---:|---:|---:|---:|
| Tamaño de página (bytes) | 4096 | 4096 | 4096 | 4096 |
| Marcos libres | 32531 | 32527 | 32527 | 32531 |
| Memoria física libre (KiB) | 130124 | 130108 | 130108 | 130124 |
| Memoria virtual del proceso (bytes) | 20480 | 36864 | 36864 | 20480 |

#### Comprobación matemática

- Marcos utilizados = 32531 - 32527 = 4
- Marcos recuperados = 32531 - 32527 = 4
- Memoria física utilizada = 130124 - 130108 = 16 KiB
- Incremento de memoria virtual = 36864 - 20480 = 16384 bytes

#### Interpretación

Durante la reserva se observó una disminución de cuatro
marcos libres y un incremento de 16384 bytes en el tamaño
de memoria virtual del proceso.

Después de realizar la escritura, los valores permanecieron
constantes. Finalmente, al liberar la memoria solicitada,
se recuperaron los cuatro marcos y se restableció el tamaño
virtual inicial del proceso.

### 5.3. Experimentación con dieciséis páginas

En el segundo experimento se incrementó la cantidad de
páginas solicitadas a dieciséis, manteniendo el mismo
procedimiento de asignación, escritura y liberación.

#### Cálculo previo

- Cantidad de páginas: 16
- Tamaño de página: 4096 bytes
- Memoria solicitada: 16 × 4096 = 65536 bytes
- Equivalencia: 64 KiB

**Evidencia 3. Asignación, escritura y liberación de dieciséis páginas.**

![Experimento con dieciséis páginas](evidencias/03_memtest_16.png)

#### Resultados obtenidos

| Indicador | Inicial | Reserva | Escritura | Liberación |
|---|---:|---:|---:|---:|
| Tamaño de página (bytes) | 4096 | 4096 | 4096 | 4096 |
| Marcos libres | 32531 | 32515 | 32515 | 32531 |
| Memoria física libre (KiB) | 130124 | 130060 | 130060 | 130124 |
| Memoria virtual del proceso (bytes) | 20480 | 86016 | 86016 | 20480 |

#### Comprobación matemática

- Marcos utilizados = 32531 - 32515 = 16
- Marcos recuperados = 32531 - 32515 = 16
- Memoria física utilizada = 130124 - 130060 = 64 KiB
- Incremento de memoria virtual = 86016 - 20480 = 65536 bytes

#### Interpretación

Se comprobó que la solicitud de dieciséis páginas produjo
una disminución de 64 KiB en la memoria física disponible.

La escritura de datos fue verificada correctamente en
las dieciséis páginas. Después de la liberación se
recuperaron los recursos utilizados durante el experimento.

### 5.4. Comparación de resultados

Se compararon los resultados de ambos experimentos para
analizar la relación entre la cantidad de páginas solicitadas
y el consumo de memoria física.

| Indicador | Experimento 1 | Experimento 2 |
|---|---:|---:|
| Páginas solicitadas | 4 | 16 |
| Tamaño de página (bytes) | 4096 | 4096 |
| Memoria solicitada (bytes) | 16384 | 65536 |
| Memoria física utilizada (KiB) | 16 | 64 |
| Marcos utilizados | 4 | 16 |
| Marcos recuperados | 4 | 16 |
| Recuperación observada | 100 % | 100 % |
| Escritura verificada | Sí | Sí |

#### Análisis comparativo

Al cuadruplicar la cantidad de páginas solicitadas,
el consumo de memoria física observado también se
cuadruplicó, pasando de 16 KiB a 64 KiB.

En ambos experimentos se observó que la asignación
de memoria física se produjo durante la reserva.

Este comportamiento se relaciona con la implementación
de `sbrk()` en la versión utilizada de xv6, que emplea
el mecanismo de asignación inmediata `SBRK_EAGER`.

Por esta razón, la escritura posterior sobre las páginas
reservadas no produjo una disminución adicional de los
marcos disponibles.

Finalmente, se comprobó la recuperación de los recursos
en ambos escenarios mediante la comparación de los valores
iniciales y finales.

## 6. Seguridad y protección

### 6.1. Validación de parámetros

La llamada al sistema `getmeminfo` incorpora mecanismos
de validación para controlar la transferencia de información
entre el espacio de usuario y el núcleo.

| Mecanismo | Función |
|---|---|
| `argaddr()` | Obtiene la dirección proporcionada por el usuario. |
| `argint()` | Obtiene el tamaño del búfer proporcionado. |
| `sizeof()` | Determina el espacio requerido por la estructura. |
| `p->sz` | Permite comprobar los límites de memoria del proceso. |
| `copyout()` | Transfiere información desde el núcleo al espacio de usuario. |
| `acquire()` | Protege el acceso concurrente a la lista de marcos libres. |
| `release()` | Libera el bloqueo de la estructura compartida. |

La llamada devuelve 0 cuando la operación se realiza
correctamente y -1 cuando se detecta un error.

La estructura meminfo contiene cuatro campos de tipo
uint64, por lo que requiere un espacio de 32 bytes.

### 6.2. Pruebas de seguridad

Se implementaron siete escenarios de prueba para comprobar
el comportamiento de la llamada al sistema ante parámetros
válidos e inválidos.

**Evidencia 4. Validación de parámetros y protección de memoria.**

![Pruebas de seguridad](evidencias/04_seguridad.png)

#### Resultados obtenidos

| Prueba | Esperado | Obtenido | Estado |
|---|---:|---:|---|
| Consulta válida inicial | 0 | 0 | Correcto |
| Puntero nulo | -1 | -1 | Correcto |
| Búfer insuficiente | -1 | -1 | Correcto |
| Tamaño negativo | -1 | -1 | Correcto |
| Dirección fuera del proceso | -1 | -1 | Correcto |
| Espacio restante insuficiente | -1 | -1 | Correcto |
| Consulta válida final | 0 | 0 | Correcto |

#### Porcentaje de pruebas satisfactorias

Porcentaje = (Pruebas correctas / Total de pruebas) × 100

Porcentaje = (7 / 7) × 100

**Resultado = 100 %**

#### Interpretación

Los cinco escenarios con parámetros incorrectos fueron
rechazados mediante el retorno del valor -1.

La consulta válida realizada después de las pruebas
incorrectas permitió comprobar que la llamada al sistema
continuaba funcionando correctamente.

Los resultados obtenidos demuestran que los mecanismos
implementados respondieron adecuadamente ante los
escenarios evaluados.

## 7. Análisis de resultados

### 7.1. Diferencia entre página y marco de página

Una página es una unidad de tamaño fijo en la que se divide
el espacio de direcciones virtuales de un proceso, mientras
que un marco de página es una unidad de igual tamaño
ubicada en la memoria física.

La relación entre ambos elementos se establece mediante
la tabla de páginas, que permite traducir las direcciones
virtuales a direcciones físicas.

En xv6, tanto las páginas como los marcos tienen un tamaño
de 4096 bytes, equivalente a 4 KiB.

Durante el primer experimento se solicitaron cuatro páginas,
lo que representó una asignación de 16384 bytes y una
disminución de cuatro marcos libres.

La paginación permite que las páginas consecutivas de un
proceso se almacenen en marcos físicos no necesariamente
contiguos.

### 7.2. Administración de memoria física en xv6

El sistema operativo xv6 administra la memoria física
disponible mediante una lista enlazada de marcos libres
denominada `kmem.freelist`.

Cada marco libre contiene una estructura `struct run`
que almacena la referencia al siguiente elemento de la lista.

Cuando el sistema requiere memoria física, la función
`kalloc()` obtiene el primer marco disponible y lo retira
de la lista.

Cuando un marco deja de utilizarse, la función `kfree()`
lo reincorpora al inicio de la lista para permitir su
posterior reutilización.

La función implementada `contar_marcos_libres()` recorre
esta estructura utilizando un puntero auxiliar y un contador,
sin modificar la disponibilidad de los marcos.

Durante los experimentos se comprobó que la cantidad de
marcos libres disminuyó al reservar memoria y recuperó
su valor inicial después de la liberación.

### 7.3. Diferencia entre memoria virtual y física asignada

El tamaño de memoria virtual de un proceso representa
la extensión de su espacio de direcciones, mientras que
la memoria física asignada corresponde a los marcos de
memoria utilizados para respaldar sus páginas.

En xv6, el campo `sz` de la estructura `proc` registra
el tamaño del espacio virtual del proceso en bytes.

Ambos valores pueden diferir debido al redondeo de las
asignaciones a páginas completas y a mecanismos como
la asignación diferida de memoria.

En la versión utilizada de xv6, la función `sbrk()` emplea
la modalidad de asignación inmediata `SBRK_EAGER`.

Por esta razón, durante los experimentos se observó que
los marcos libres disminuyeron al realizar la reserva y
permanecieron constantes durante la escritura posterior.

Este comportamiento se relaciona con los conceptos de
memoria virtual y memoria residente estudiados en Linux
mediante los indicadores VSZ y RSS.

El comando meminfo implementado presenta el tamaño virtual
del proceso y la memoria física libre global del sistema,
por lo que no representa una medición directa de la
memoria residente individual del proceso.

### 7.4. Intercambio de páginas en xv6 y Linux

La versión estándar de xv6 utilizada en el proyecto no
implementa un mecanismo de intercambio de páginas entre
la memoria física y el almacenamiento secundario.

Cuando la lista de marcos libres se encuentra vacía,
la función `kalloc()` devuelve un puntero nulo, indicando
que no existen marcos disponibles para realizar la asignación.

En sistemas operativos como Linux, cuando se dispone de
espacio de intercambio configurado, determinadas páginas
de memoria pueden trasladarse al almacenamiento secundario
para liberar memoria física.

La asignación diferida y el intercambio de páginas
corresponden a mecanismos diferentes. La primera permite
posponer la asignación de memoria física hasta que sea
necesaria, mientras que el intercambio permite trasladar
contenido de memoria al almacenamiento secundario.

La ausencia de intercambio en xv6 simplifica su implementación,
pero limita su capacidad para administrar situaciones de
alta demanda de memoria física.
#### Comparación de la gestión de memoria entre xv6 y Linux

| Característica | xv6 | Linux |
|---|---|---|
| Memoria virtual | Sí | Sí |
| Paginación | Sí | Sí |
| Tamaño de página | 4 KiB | Depende de la arquitectura y configuración |
| Asignación diferida | Disponible en la versión utilizada | Sí |
| Intercambio de páginas con disco | No | Sí, cuando está configurado |
| Reemplazo de páginas mediante swap | No | Disponible |
| Administración de memoria | Simplificada | Avanzada |

## 8. Conclusiones

1. Se implementó una llamada al sistema que permite consultar
   dinámicamente información relacionada con la administración
   de memoria física y virtual en xv6.

2. Se comprobó que la memoria física disponible se administra
   mediante una lista enlazada de marcos libres, cuyo recorrido
   debe protegerse mediante mecanismos de exclusión mutua.

3. Los experimentos realizados con cuatro y dieciséis páginas
   permitieron comprobar la relación proporcional entre la
   cantidad de páginas solicitadas y el consumo de memoria
   física observado, obteniendo valores de 16 KiB y 64 KiB,
   respectivamente.

4. La liberación explícita de memoria permitió recuperar los
   cuatro y dieciséis marcos utilizados en los experimentos,
   restableciendo los valores iniciales registrados en ambas
   pruebas.

5. Las siete pruebas de seguridad realizadas permitieron
   comprobar el funcionamiento de las validaciones implementadas
   ante parámetros correctos e incorrectos, incluyendo punteros
   nulos, direcciones inválidas y tamaños de búfer insuficientes.

## 9. Referencias bibliográficas

- Universidad Nacional Jorge Basadre Grohmann. (2026).
  Práctica 08: Simulación de gestión de memoria en Linux (II).
  Asignatura de Sistemas Operativos.

- Universidad Nacional Jorge Basadre Grohmann. (2026).
  Unidad 02: Evaluación de producto.
  Asignatura de Sistemas Operativos.

- Massachusetts Institute of Technology. (s. f.).
  xv6-riscv: Código fuente del sistema operativo xv6.
  https://github.com/mit-pdos/xv6-riscv

- Massachusetts Institute of Technology. (s. f.).
  Código fuente del administrador de memoria física de xv6.
  https://github.com/mit-pdos/xv6-riscv/blob/fa2ddcb7ca87a77af579380a6eafd5aff163b44f/kernel/kalloc.c

- Massachusetts Institute of Technology. (s. f.).
  Código fuente del administrador de memoria virtual de xv6.
  https://github.com/mit-pdos/xv6-riscv/blob/fa2ddcb7ca87a77af579380a6eafd5aff163b44f/kernel/vm.c

- Massachusetts Institute of Technology. (s. f.).
  Implementación de llamadas al sistema en xv6.
  https://github.com/mit-pdos/xv6-riscv/blob/fa2ddcb7ca87a77af579380a6eafd5aff163b44f/kernel/sysproc.c
