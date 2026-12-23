#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int pid = getpid();
  printf("PID: %d | Parent PID: %d\n", pid, getppid());
  printf("Active processes: %d\n", getnumprocs());
  printf("Syscalls made by this process: %d\n", getsyscallcount(pid));
  printf("Free kernel memory: %d bytes\n", getfreemem());
  exit(0);
}
