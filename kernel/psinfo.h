#ifndef XV6_PSINFO_H
#define XV6_PSINFO_H

struct psinfo_entry {
  int pid;             // Identificador del proceso
  int state;           // Estado del proceso
  uint64 dispatches;   // Numero de despachos
  char name[16];       // Nombre del proceso
};

#endif
