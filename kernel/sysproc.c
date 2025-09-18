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
  myproc()->sz += n;
  if (n < 0)
  {
    uvmdealloc(myproc()->pagetable, addr, myproc()->sz);
  }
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
  while (ticks - ticks0 < n)
  {
    if (killed(myproc()))
    {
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
sys_pgtPrint(void)
{
  struct proc *P = myproc();
  pagetable_t pg_table1 = P->pagetable;

  //int count = 0;
  for (int i = 0; i < 512; i++)
  {
    pte_t pt_entry1 = pg_table1[i];
    if ((pt_entry1 & PTE_V) != 0)
    {
      pagetable_t pg_table2 = (pagetable_t)PTE2PA(pt_entry1);
      for (int j = 0; j < 512; j++)
      {
        pte_t pt_entry2 = pg_table2[j];
        if ((pt_entry2 & PTE_V) != 0)
        {
          pagetable_t pg_table3 = (pagetable_t)PTE2PA(pt_entry2);
          for (int k = 0; k < 512; k++)
          {
            pte_t pt_entry3 = pg_table3[k];
            if ((pt_entry3 & PTE_V) != 0 && (pt_entry3 & PTE_U) != 0)
            {
              int a = (i << 30) + (j << 21) + (k << 12);
              printf("PTE %d: Virtual Address %p, Physical Address %p\n", k, a, PTE2PA(pt_entry3));
             // count++;
            }
          }
        }
      }
    }
  }

  return 0;
}

uint64
sys_pgaccess(void)
{

  uint64 la, usera;
  int n;
  argaddr(0, &la);
  argint(1, &n);
  argaddr(2, &usera);

  uint64 bm = 0;
  struct proc *p = myproc();
  pagetable_t pagetable = p->pagetable;

  for (int i = 0; i < n; i++)
  {
    pte_t *pte = walk(pagetable, la, 0);
    if (*pte & PTE_V)
    {
      bm |= ((*pte & PTE_D) ? (1L << (2 * i)) : 0) | ((*pte & PTE_A) ? (1L << (2 * i + 1)) : 0);
    }
    la += PGSIZE;
    *pte &= ~PTE_A; // Set the accessed bit to 0
  }

  // check
  if (copyout(pagetable, usera, (char *)&bm, sizeof(int)))
  {
    return -1;
  }

  return 0;
}
