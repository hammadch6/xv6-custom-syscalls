#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/pinfo.h"
#include "user/user.h"

int
main(void)
{
  struct pinfo info;
  int pid = getpid();

  printf("=== xv6 Custom OS Syscalls Test ===\n");
  printf("1. PID: %d | Parent PID: %d\n", pid, getppid());
  printf("2. Active processes: %d\n", getnumprocs());
  printf("3. Free kernel memory: %d bytes\n", getfreemem());
  printf("4. Timer ticks: %d\n", getticks());
  printf("5. Exited processes so far: %d\n", getexitcount());

  setpriority(pid, 5);
  if(getprocinfo(pid, &info) == 0){
    printf("6. ProcInfo -> name: %s, prio: %d, sz: %d, syscalls: %d\n",
           info.name, info.priority, (int)info.sz, info.syscall_count);
  } else {
    printf("getprocinfo failed\n");
  }

  printf("7. Testing lifecycle (fork + exit)...\n");
  if(fork() == 0){
    exit(0);
  }
  wait(0);
  printf("   Exited processes after child exit: %d\n", getexitcount());

  exit(0);
}
