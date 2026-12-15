#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

#define TOTAL_BYTES 65536
#define MAX_BUF 1024

char buf[MAX_BUF];

void
probar_escritura(int buf_size)
{
  int fd, n, escritos = 0, llamadas_write = 0;
  int t_inicio, t_fin;

  for(int i = 0; i < buf_size; i++){
    buf[i] = 'A' + (i % 26);
  }

  fd = open("io_tmp.dat", O_CREATE | O_WRONLY | O_TRUNC);
  if(fd < 0){
    fprintf(2, "iotest: error al crear archivo temporal\n");
    exit(1);
  }

  t_inicio = uptime();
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
  close(fd);

  printf("Bufer: %d B | Writes: %d (%d ticks)\n", buf_size, llamadas_write, t_fin - t_inicio);
}

int
main(int argc, char *argv[])
{
  probar_escritura(1024);
  exit(0);
}
