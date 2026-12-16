#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/psinfo.h"
#include "user/user.h"

static struct psinfo_entry procesos[NPROC];
static int errores = 0;

// Comprobar que una entrada incorrecta sea rechazada
void
verificar(char *nombre, int resultado)
{
  printf("%s: ", nombre);

  if (resultado == -1) {
    printf("OK\n");
  } else {
    printf("FALLO\n");
    errores++;
  }
}

int
main(void)
{
  printf("PRUEBAS DE SEGURIDAD PSINFO\n\n");

  // Direccion nula
  verificar("Direccion nula", psinfo(0, NPROC));

  // Cantidades invalidas
  verificar("Capacidad cero", psinfo(procesos, 0));
  verificar("Capacidad negativa", psinfo(procesos, -1));
  verificar("Capacidad excesiva", psinfo(procesos, NPROC + 1));

  // Direccion fuera del espacio de usuario
  verificar("Direccion invalida",
            psinfo((struct psinfo_entry *)0xffffffffffffffffUL,
                   NPROC));

  // Buffer con capacidad insuficiente
  verificar("Buffer insuficiente", psinfo(procesos, 1));

  // Comprobar que la consulta valida sigue funcionando
  if (psinfo(procesos, NPROC) > 0) {
    printf("Consulta valida: OK\n");
  } else {
    printf("Consulta valida: FALLO\n");
    errores++;
  }

  printf("\nTotal de errores: %d\n", errores);

  exit(errores != 0);
}
