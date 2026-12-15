#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int fd;
  struct stat st;

  if(argc != 2){
    fprintf(2, "Uso: fileinfo <nombre_o_ruta_archivo>\n");
    exit(1);
  }

  if((fd = open(argv[1], 0)) < 0){
    fprintf(2, "fileinfo: error al abrir '%s'\n", argv[1]);
    exit(1);
  }

  if(fstat(fd, &st) < 0){
    fprintf(2, "fileinfo: error al obtener informacion de '%s'\n", argv[1]);
    close(fd);
    exit(1);
  }

  printf("Archivo : %s\n", argv[1]);
  printf("Inodo   : %d\n", st.ino);
  printf("Tamano  : %lu bytes\n", st.size);

  close(fd);
  exit(0);
}
