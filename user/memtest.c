#include "kernel/types.h"
#include "kernel/meminfo.h"
#include "user/user.h"

// Consultar y mostrar el estado de la memoria
static void
mostrar_memoria(const char *etapa, struct meminfo *info)
{
  if (getmeminfo(info, sizeof(*info)) < 0) {
    fprintf(2, "Error al consultar la memoria\n");
    exit(1);
  }

  printf("\n%s\n", etapa);
  printf("Tamano de pagina     : %lu bytes\n", info->tamPagina);
  printf("Marcos libres        : %lu\n", info->marcosLibres);
  printf("Memoria fisica libre : %lu KiB\n", info->memoriaLibre / 1024);
  printf("Memoria del proceso  : %lu bytes\n", info->memoriaProceso);
}

// Realizar una prueba de asignacion y liberacion de memoria
static void
prueba_memoria(int cantidadPaginas)
{
  struct meminfo inicial, reserva, escritura, liberacion;
  int memoriaSolicitada;
  volatile char *memoria;
  long marcosUtilizados;
  long marcosRecuperados;

  printf("\n========================================\n");
  printf("PRUEBA CON %d PAGINAS\n", cantidadPaginas);
  printf("========================================\n");

  // Consultar el estado inicial de la memoria
  mostrar_memoria("1. ESTADO INICIAL", &inicial);

  // Calcular la cantidad de memoria a solicitar
  memoriaSolicitada = cantidadPaginas * inicial.tamPagina;

  printf("\nPaginas solicitadas  : %d\n", cantidadPaginas);
  printf("Memoria solicitada   : %d bytes\n", memoriaSolicitada);

  // Solicitar memoria al sistema operativo
  memoria = sbrk(memoriaSolicitada);

  if (memoria == SBRK_ERROR) {
    fprintf(2, "Error al solicitar memoria\n");
    exit(1);
  }

  // Consultar el estado despues de la reserva
  mostrar_memoria("2. DESPUES DE RESERVAR", &reserva);

  // Escribir un dato en cada pagina solicitada
  for (int i = 0; i < cantidadPaginas; i++) {
    memoria[i * inicial.tamPagina] = 'A' + i;
  }

  // Verificar los datos escritos
  for (int i = 0; i < cantidadPaginas; i++) {
    if (memoria[i * inicial.tamPagina] != 'A' + i) {
      fprintf(2, "Error al verificar la pagina %d\n", i);
      exit(1);
    }
  }

  printf("\nEscritura verificada en %d paginas\n", cantidadPaginas);

  // Consultar el estado despues de escribir
  mostrar_memoria("3. DESPUES DE ESCRIBIR", &escritura);

  // Liberar la memoria solicitada
  if (sbrk(-memoriaSolicitada) == SBRK_ERROR) {
    fprintf(2, "Error al liberar memoria\n");
    exit(1);
  }

  // Consultar el estado despues de liberar
  mostrar_memoria("4. DESPUES DE LIBERAR", &liberacion);

  // Calcular los marcos utilizados y recuperados
  marcosUtilizados = (long)inicial.marcosLibres
                   - (long)escritura.marcosLibres;

  marcosRecuperados = (long)liberacion.marcosLibres
                    - (long)escritura.marcosLibres;

  // Mostrar el resumen del experimento
  printf("\nRESUMEN DE LA PRUEBA\n");
  printf("Paginas solicitadas  : %d\n", cantidadPaginas);
  printf("Marcos utilizados    : %ld\n", marcosUtilizados);
  printf("Marcos recuperados   : %ld\n", marcosRecuperados);

  // Comprobar la recuperacion de memoria virtual
  if (inicial.memoriaProceso == liberacion.memoriaProceso)
    printf("Memoria virtual recuperada correctamente\n");
  else
    printf("Diferencia en la memoria virtual del proceso\n");

  // Comparar la memoria fisica libre del sistema
  if (inicial.marcosLibres == liberacion.marcosLibres)
    printf("Marcos libres restaurados al valor inicial\n");
  else
    printf("Se observa una variacion en los marcos libres\n");
}

// Comparar el resultado obtenido con el resultado esperado
static int
verificar_resultado(const char *prueba, int resultado, int esperado)
{
  printf("\n%s\n", prueba);
  printf("Resultado esperado : %d\n", esperado);
  printf("Resultado obtenido : %d\n", resultado);

  if (resultado == esperado) {
    printf("Estado             : CORRECTO\n");
    return 1;
  }

  printf("Estado             : INCORRECTO\n");
  return 0;
}

// Evaluar la validacion de parametros de getmeminfo
static void
pruebas_seguridad(void)
{
  struct meminfo info;
  struct meminfo *direccionInvalida;
  int tamBuffer = sizeof(info);
  int resultado;
  int correctas = 0;
  uint64 limite;

  printf("\n========================================\n");
  printf("PRUEBAS DE SEGURIDAD Y PROTECCION\n");
  printf("========================================\n");

  // Prueba 1: consulta con parametros validos
  resultado = getmeminfo(&info, tamBuffer);

  correctas += verificar_resultado(
    "1. Consulta valida inicial", resultado, 0);

  if (resultado != 0)
    exit(1);

  limite = info.memoriaProceso;

  // Prueba 2: puntero nulo
  resultado = getmeminfo(0, tamBuffer);

  correctas += verificar_resultado(
    "2. Puntero nulo", resultado, -1);

  // Prueba 3: buffer insuficiente
  resultado = getmeminfo(&info, tamBuffer - 1);

  correctas += verificar_resultado(
    "3. Buffer insuficiente", resultado, -1);

  // Prueba 4: tamano negativo
  resultado = getmeminfo(&info, -1);

  correctas += verificar_resultado(
    "4. Tamano negativo", resultado, -1);

  // Prueba 5: direccion fuera del espacio del proceso
  direccionInvalida = (struct meminfo *)limite;
  resultado = getmeminfo(direccionInvalida, tamBuffer);

  correctas += verificar_resultado(
    "5. Direccion fuera del espacio del proceso", resultado, -1);

  // Prueba 6: espacio restante insuficiente
  direccionInvalida = (struct meminfo *)(limite - sizeof(uint64));
  resultado = getmeminfo(direccionInvalida, tamBuffer);

  correctas += verificar_resultado(
    "6. Espacio restante insuficiente", resultado, -1);

  // Prueba 7: comprobar el funcionamiento posterior
  resultado = getmeminfo(&info, tamBuffer);

  correctas += verificar_resultado(
    "7. Consulta valida final", resultado, 0);

  // Resumen de las pruebas
  printf("\nRESUMEN DE SEGURIDAD\n");
  printf("Total de pruebas    : 7\n");
  printf("Pruebas correctas   : %d\n", correctas);
  printf("Pruebas incorrectas : %d\n", 7 - correctas);

  if (correctas == 7)
    printf("Todas las pruebas fueron satisfactorias\n");
  else
    exit(1);
}

int
main(void)
{
  printf("\nEXPERIMENTACION CON LA GESTION DE MEMORIA\n");

  // Primer experimento con 4 paginas
  prueba_memoria(4);

  // Segundo experimento con 16 paginas
  prueba_memoria(16);

  //validacion de parametro y proteccion de memoria
  pruebas_seguridad();

  exit(0);
}
