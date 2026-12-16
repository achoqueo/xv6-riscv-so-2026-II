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

int
main(void)
{
  struct meminfo inicial, reserva, escritura;
  int cantidadPaginas = 4;
  int memoriaSolicitada;
  volatile char *memoria;

  printf("\nPRUEBA DE GESTION DE MEMORIA\n");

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

  exit(0);
}
