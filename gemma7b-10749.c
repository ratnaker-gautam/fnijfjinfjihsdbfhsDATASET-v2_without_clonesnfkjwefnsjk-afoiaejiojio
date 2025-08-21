//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <sys/sysinfo.h>

#define MAX_PROC_NUM 1024

typedef struct Process {
  char name[256];
  int pid;
  int cpu_usage;
  int memory_usage;
} Process;

Process processes[MAX_PROC_NUM];

void get_process_info() {
  int i = 0;
  for (i = 0; i < MAX_PROC_NUM; i++) {
    processes[i].name[0] = '\0';
    processes[i].pid = -1;
    processes[i].cpu_usage = -1;
    processes[i].memory_usage = -1;
  }

  FILE *fp = popen("ps -eo pid,name,cpu,rss", "r");
  char line[256];

  while (fgets(line, 256, fp) != NULL) {
    char *pid_str = strtok(line, " ");
    int pid = atoi(pid_str);
    char *name = strtok(NULL, " ");
    char *cpu_usage_str = strtok(NULL, " ");
    int cpu_usage = atoi(cpu_usage_str);
    char *memory_usage_str = strtok(NULL, " ");
    int memory_usage = atoi(memory_usage_str);

    processes[i].pid = pid;
    strcpy(processes[i].name, name);
    processes[i].cpu_usage = cpu_usage;
    processes[i].memory_usage = memory_usage;

    i++;
  }

  pclose(fp);
}

int main() {
  get_process_info();

  for (int i = 0; i < MAX_PROC_NUM; i++) {
    if (processes[i].name[0] != '\0') {
      printf("Process name: %s, PID: %d, CPU usage: %.2f%%, Memory usage: %.2f KB\n", processes[i].name, processes[i].pid, processes[i].cpu_usage, processes[i].memory_usage);
    }
  }

  return 0;
}