//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_PROC_NUMBER 10

typedef struct Process {
  char name[20];
  int pid;
  double cpu_usage;
} Process;

Process processes[MAX_PROC_NUMBER];

void calculate_cpu_usage(int pid) {
  FILE *file = fopen("/proc/stat", "r");
  char line[1024];
  char *p, *q;
  int sys_time, user_time, idle_time;

  fscanf(file, "pid %d", &pid);
  fgets(line, 1024, file);

  p = strchr(line, "utime");
  user_time = atoi(p + 1);

  p = strchr(line, "stime");
  sys_time = atoi(p + 1);

  p = strchr(line, "idle");
  idle_time = atoi(p + 1);

  processes[pid].cpu_usage = (double)(user_time + sys_time) / (double)(user_time + sys_time + idle_time) * 100.0;
  fclose(file);
}

int main() {
  int i, j;

  for (i = 0; i < MAX_PROC_NUMBER; i++) {
    processes[i].name[0] = '\0';
    processes[i].pid = -1;
    processes[i].cpu_usage = 0.0;
  }

  for (j = 0; j < 10; j++) {
    calculate_cpu_usage(j);
  }

  for (i = 0; i < MAX_PROC_NUMBER; i++) {
    if (processes[i].name[0] != '\0') {
      printf("%s has a CPU usage of %.2f%%.\n", processes[i].name, processes[i].cpu_usage);
    }
  }

  return 0;
}