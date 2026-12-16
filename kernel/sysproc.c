#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"
#include "meminfo.h"

#include "psinfo.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0; // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if (t == SBRK_EAGER || n < 0) {
    if (growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if (addr + n < addr)
      return -1;
    if (addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if (n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while (ticks - ticks0 < n) {
    if (killed(myproc())) {
      release(&tickslock);
      return -1;
    }
    sleep_prepare(&ticks);
    release(&tickslock);
    sleep();
    acquire(&tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

// Obtiene la informacion de memoria fisica y virtual
// del sistema y del proceso actual.
uint64
sys_getmeminfo(void)
{
  struct meminfo info = {0};
  struct proc *p = myproc();
  uint64 direccion;
  int tamBuffer;

  // Obtener los parametros del usuario
  argaddr(0, &direccion);
  argint(1, &tamBuffer);

  // Validar la direccion y el tamano del buffer
  if (direccion == 0 || tamBuffer < (int)sizeof(info))
    return -1;

  // Verificar los limites de memoria del proceso
  if (direccion >= p->sz || sizeof(info) > p->sz - direccion)
    return -1;

  // Obtener la informacion de memoria
  info.tamPagina = PGSIZE;
  info.marcosLibres = contar_marcos_libres();
  info.memoriaLibre = info.marcosLibres * info.tamPagina;
  info.memoriaProceso = p->sz;

  // Transferir la informacion al espacio de usuario
  if (copyout(p->pagetable, p->sz, direccion,
              (char *)&info, sizeof(info)) < 0)
    return -1;

  return 0;
}

uint64
sys_psinfo(void)
{
  uint64 addr;
  int max;

  // Obtener los parametros enviados por el usuario
  argaddr(0, &addr);
  argint(1, &max);

  // Validar direccion y cantidad de procesos
  if (addr == 0 || max <= 0 || max > NPROC)
    return -1;

  // Verificar los limites de la memoria del proceso
  if (addr >= myproc()->sz ||
      (uint64)max * sizeof(struct psinfo_entry) >
      myproc()->sz - addr)
    return -1;

  // Obtener la informacion de los procesos
  return getpsinfo(addr, max);
}
