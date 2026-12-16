// Comando fileinfo - Entregable 3 (Gestion de archivos en xv6)
// Consulta metadatos del inodo mediante fstat() y calcula bloques estimados.
#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "user/user.h"

char*
get_filetype(short type)
{
  switch(type){
  case T_DIR:    return "Directorio";
  case T_FILE:   return "Archivo regular";
  case T_DEVICE: return "Dispositivo";
  default:       return "Desconocido";
  }
}

int
main(int argc, char *argv[])
{
  int fd;
  struct stat st;

  // Validacion de parametros
  if(argc != 2){
    fprintf(2, "Uso: fileinfo <nombre_o_ruta_archivo>\n");
    exit(1);
  }

  // Abrir archivo
  if((fd = open(argv[1], 0)) < 0){
    fprintf(2, "fileinfo: no se puede abrir '%s' (no existe o sin acceso)\n", argv[1]);
    exit(1);
  }

  // Consultar metadatos del inodo
  if(fstat(fd, &st) < 0){
    fprintf(2, "fileinfo: error al leer metadatos de '%s'\n", argv[1]);
    close(fd);
    exit(1);
  }

  // Calculo redondeado hacia arriba: ceil(size / BSIZE)
  uint bloques = (st.size + BSIZE - 1) / BSIZE;

  printf("Archivo          : %s\n", argv[1]);
  printf("Tipo             : %s\n", get_filetype(st.type));
  printf("Inodo            : %d\n", st.ino);
  printf("Tamano           : %lu bytes\n", st.size);
  printf("Enlaces          : %d\n", st.nlink);
  printf("Tamano de bloque : %d bytes\n", BSIZE);
  printf("Bloques de datos : %d (estimado)\n", bloques);

  close(fd);
  exit(0);
}
