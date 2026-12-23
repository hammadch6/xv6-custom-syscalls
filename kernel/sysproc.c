#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "pinfo.h"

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

extern struct proc proc[NPROC];

uint64
sys_getppid(void)
{
  struct proc *p = myproc();
  if(p->parent)
    return p->parent->pid;
  return 0;
}

uint64
sys_getnumprocs(void)
{
  struct proc *p;
  int count = 0;
  for(p = proc; p < &proc[NPROC]; p++){
    acquire(&p->lock);
    if(p->state != UNUSED)
      count++;
    release(&p->lock);
  }
  return count;
}

uint64
sys_getsyscallcount(void)
{
  int pid;
  struct proc *p;
  argint(0, &pid);
  for(p = proc; p < &proc[NPROC]; p++){
    acquire(&p->lock);
    if(p->pid == pid && p->state != UNUSED){
      int cnt = p->syscall_count;
      release(&p->lock);
      return cnt;
    }
    release(&p->lock);
  }
  return -1;
}

uint64
sys_getfreemem(void)
{
  return freemem_bytes();
}

extern int exit_count;

uint64
sys_getticks(void)
{
  uint xticks;
  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

uint64
sys_getexitcount(void)
{
  return exit_count;
}

uint64
sys_getprocinfo(void)
{
  int pid;
  uint64 addr;
  struct proc *p;
  struct pinfo info;

  argint(0, &pid);
  argaddr(1, &addr);

  for(p = proc; p < &proc[NPROC]; p++){
    acquire(&p->lock);
    if(p->pid == pid && p->state != UNUSED){
      info.pid = p->pid;
      info.ppid = p->parent ? p->parent->pid : 0;
      info.state = p->state;
      info.priority = p->priority;
      info.sz = p->sz;
      info.syscall_count = p->syscall_count;
      safestrcpy(info.name, p->name, sizeof(info.name));
      release(&p->lock);

      if(copyout(myproc()->pagetable, addr, (char *)&info, sizeof(info)) < 0)
        return -1;
      return 0;
    }
    release(&p->lock);
  }
  return -1;
}

uint64
sys_setpriority(void)
{
  int pid, prio;
  struct proc *p;

  argint(0, &pid);
  argint(1, &prio);
  if(prio < 1)
    prio = 1;

  for(p = proc; p < &proc[NPROC]; p++){
    acquire(&p->lock);
    if(p->pid == pid && p->state != UNUSED){
      p->priority = prio;
      release(&p->lock);
      return 0;
    }
    release(&p->lock);
  }
  return -1;
}
