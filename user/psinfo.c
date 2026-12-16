#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/psinfo.h"
#include "user/user.h"

// Buffer para almacenar los procesos
static struct psinfo_entry procesos[NPROC];

// Nombres de los estados de los procesos
static char *estados[] = {
  "UNUSED",
  "USED",
  "SLEEPING",
  "RUNNABLE",
  "RUNNING",
  "ZOMBIE"
};

int
main(void)
{
  // Consultar los procesos del sistema
  int n = psinfo(procesos, NPROC);

  if (n < 0) {
    printf("Error al consultar los procesos\n");
    exit(1);
  }

  // Mostrar encabezado
  printf("PID\tNOMBRE\tESTADO\t\tDESPACHOS\n");

  // Mostrar informacion de cada proceso
  for (int i = 0; i < n; i++) {
    printf("%d\t%s\t%s\t\t%lu\n",
           procesos[i].pid,
           procesos[i].name,
           estados[procesos[i].state],
           procesos[i].dispatches);
  }

  exit(0);
}
