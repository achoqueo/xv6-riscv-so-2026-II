#ifndef MEMINFO_H
#define MEMINFO_H

// Informacion sobre la gestion de memoria del sistema
struct meminfo {
  uint64 tamPagina;
  uint64 marcosLibres;
  uint64 memoriaLibre;
  uint64 memoriaProceso;
};

#endif
