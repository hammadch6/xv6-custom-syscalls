struct pinfo {
  int pid;
  int ppid;
  int state;
  int priority;
  uint64 sz;
  int syscall_count;
  char name[16];
};
