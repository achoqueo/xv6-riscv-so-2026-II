#include "kernel/types.h"
#include "kernel/meminfo.h"
#include "user/user.h"

int
main(void)
{
  struct meminfo info;
  uint64 memoriaKiB;

  // Consultar la informacion de memoria del sistema
  if (getmeminfo(&info, sizeof(info)) < 0) {
    fprintf(2, "Error al obtener la informacion de memoria\n");
    exit(1);
  }

  // Convertir la memoria fisica libre de bytes a KiB
  memoriaKiB = info.memoriaLibre / 1024;

  // Mostrar los resultados obtenidos
  printf("\nINFORMACION DE MEMORIA\n");
  printf("Tamano de pagina     : %lu bytes\n", info.tamPagina);
  printf("Marcos libres        : %lu\n", info.marcosLibres);
  printf("Memoria fisica libre : %lu KiB\n", memoriaKiB);
  printf("Memoria del proceso  : %lu bytes\n", info.memoriaProceso);
  printf("\n");

  exit(0);
}
