#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/psinfo.h"
#include "user/user.h"

#define HIJOS 3
#define ITERACIONES 300000000

static struct psinfo_entry procesos[NPROC];

int
main(void)
{
  int pids[HIJOS];
  int fin[2], espera[2];
  int ticks[HIJOS];
  int inicio, total;
  char aviso;

  // Crear canales de comunicacion
  if (pipe(fin) < 0)
    exit(1);

  if (pipe(espera) < 0) {
    close(fin[0]);
    close(fin[1]);
    exit(1);
  }

  inicio = uptime();

  // Crear tres procesos hijos
  for (int i = 0; i < HIJOS; i++) {
    pids[i] = fork();

    if (pids[i] < 0) {
      printf("Error al crear proceso\n");
      exit(1);
    }

    if (pids[i] == 0) {
      close(fin[0]);
      close(espera[1]);

      int comienzo = uptime();
      volatile uint64 suma = 0;

      // Misma carga de trabajo para cada hijo
      for (int j = 0; j < ITERACIONES; j++)
        suma += j;

      int resultado[2] = {
        getpid(), uptime() - comienzo
      };

      uint64 esperado = (uint64)ITERACIONES * (ITERACIONES - 1) / 2;

      if (suma != esperado) {
        printf("Erro: suma incorrecta\n");
        exit(1);
      }

      // Enviar PID y tiempo al padre
      write(fin[1], resultado, sizeof(resultado));
      close(fin[1]);

      // Esperar hasta que el padre consulte psinfo
      read(espera[0], &aviso, 1);
      close(espera[0]);

      exit(0);
    }
  }

  close(fin[1]);
  close(espera[0]);

  // Recibir los resultados de los hijos
  for (int i = 0; i < HIJOS; i++) {
    int resultado[2];

    if (read(fin[0], resultado,
             sizeof(resultado)) != sizeof(resultado)) {
      printf("Error al recibir resultados\n");
      exit(1);
    }

    for (int j = 0; j < HIJOS; j++)
      if (pids[j] == resultado[0])
        ticks[j] = resultado[1];
  }

  total = uptime() - inicio;
  close(fin[0]);

  // Consultar procesos antes de que finalicen
  int n = psinfo(procesos, NPROC);

  if (n < 0) {
    printf("Error al consultar procesos\n");
    exit(1);
  }

  printf("PID\tTICKS\tDESPACHOS\n");

  for (int i = 0; i < HIJOS; i++) {
    for (int j = 0; j < n; j++) {
      if (procesos[j].pid == pids[i]) {
        printf("%d\t%d\t%lu\n",
               pids[i], ticks[i],
               procesos[j].dispatches);
        break;
      }
    }
  }

  // Permitir que los hijos finalicen
  close(espera[1]);

  for (int i = 0; i < HIJOS; i++)
    wait(0);

  printf("Tiempo total: %d ticks\n", total);
  printf("Suma verificada en los tres hijos: %lu\n",
       (uint64)ITERACIONES * (ITERACIONES - 1) / 2);

  exit(0);
}
