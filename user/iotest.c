// Programa experimental iotest - Entregable 3 (Entrada/Salida en xv6)
// Compara llamadas al sistema y ticks usando buferes de 1, 128 y 1024 bytes.
#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

#define TOTAL_BYTES 4096  
#define MAX_BUF 1024

char buf[MAX_BUF];

void
ejecutar_prueba(int buf_size)
{
  int fd, n, escritos, leidos;
  int llamadas_write = 0, llamadas_read = 0;
  int t_inicio, t_fin, ticks_write, ticks_read;

  for(int i = 0; i < buf_size; i++){
    buf[i] = 'A' + (i % 26);
  }

  // 1. Prueba de Escritura
  fd = open("io_tmp.dat", O_CREATE | O_WRONLY | O_TRUNC);
  if(fd < 0){
    fprintf(2, "iotest: error al crear archivo temporal\n");
    exit(1);
  }

  t_inicio = uptime();
  escritos = 0;
  while(escritos < TOTAL_BYTES){
    int por_escribir = (TOTAL_BYTES - escritos < buf_size) ? (TOTAL_BYTES - escritos) : buf_size;
    n = write(fd, buf, por_escribir);
    if(n != por_escribir){
      fprintf(2, "iotest: error de escritura\n");
      close(fd);
      exit(1);
    }
    escritos += n;
    llamadas_write++;
  }
  t_fin = uptime();
  ticks_write = t_fin - t_inicio;
  close(fd);

  // 2. Prueba de Lectura
  fd = open("io_tmp.dat", O_RDONLY);
  if(fd < 0){
    fprintf(2, "iotest: error al abrir archivo temporal\n");
    exit(1);
  }

  t_inicio = uptime();
  leidos = 0;
  while(leidos < TOTAL_BYTES){
    int por_leer = (TOTAL_BYTES - leidos < buf_size) ? (TOTAL_BYTES - leidos) : buf_size;
    n = read(fd, buf, por_leer);
    if(n <= 0)
      break;
    leidos += n;
    llamadas_read++;
  }
  t_fin = uptime();
  ticks_read = t_fin - t_inicio;
  close(fd);

  // Borrar temporal para liberar bloques en disco
  unlink("io_tmp.dat");

  printf("Bufer: %d B | Writes: %d (%d ticks) | Reads: %d (%d ticks)\n",
         buf_size, llamadas_write, ticks_write, llamadas_read, ticks_read);
}

int
main(int argc, char *argv[])
{
  int tamanos[] = {1, 128, 1024};

  printf("=== EXPERIMENTO E/S (%d bytes) ===\n", TOTAL_BYTES);
  for(int i = 0; i < 3; i++){
    ejecutar_prueba(tamanos[i]);
  }
  exit(0);
}
