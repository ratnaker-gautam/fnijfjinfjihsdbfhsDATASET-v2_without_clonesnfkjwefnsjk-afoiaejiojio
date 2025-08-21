//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/sysinfo.h>
#include <sys/stat.h>
#include <sys/wait.h>

struct proc_info {
  pid_t pid;
  char name[16];
  long mem_usage;
  char state;
};

int main() {
  struct sysinfo info;
  struct proc_info *proc_list;
  int num_procs, i;

  if (sysinfo(&info) < 0) {
    perror("sysinfo");
    return 1;
  }

  num_procs = info.procs;
  proc_list = malloc(num_procs * sizeof(struct proc_info));
  if (!proc_list) {
    perror("malloc");
    return 1;
  }

  for (i = 0; i < num_procs; i++) {
    char proc_path[256];
    char buf[256];
    FILE *fp;

    snprintf(proc_path, sizeof(proc_path), "/proc/%d/stat", i);
    fp = fopen(proc_path, "r");
    if (!fp) {
      continue;
    }

    fgets(buf, sizeof(buf), fp);
    sscanf(buf, "%d %s %c %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %ld",
      &proc_list[i].pid, proc_list[i].name, &proc_list[i].state, &proc_list[i].mem_usage);
    fclose(fp);
  }

  printf("Process Viewer\n");
  printf("PID\tName\t\tState\tMem Usage\n");
  for (i = 0; i < num_procs; i++) {
    printf("%d\t%s\t%c\t%ld\n", proc_list[i].pid, proc_list[i].name,
      proc_list[i].state, proc_list[i].mem_usage);
  }

  free(proc_list);
  return 0;
}