#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return wait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int n;

  argint(0, &n);
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kill(pid);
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

uint64
sys_map_shared_pages(void)
{
  uint64 va, mem_size;
  int p;
  argint(0, &p);
  argaddr(1, &va);
  argaddr(2, &mem_size);

  //identify current and target processes
  struct proc *current_proc = myproc();
  struct proc *target_proc = proc_find(p);
  //mapping the shared memory
  uint64 result = map_shared_pages(target_proc, current_proc, va, mem_size);
  return result;
}

uint64
sys_unmap_shared_pages(void)
{
  uint64 address, size;
  argaddr(0, &address);
  argaddr(1, &size);

  //identify current process
  struct proc *current_proc = myproc();
  //unmapping shared memory
  uint64 result = unmap_shared_pages(current_proc, address, size);
  return result;
}