//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: active
#include <stdio.h>
#include <sys/sysinfo.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_PROC_NUM 256

typedef struct ProcessInfo {
  char name[256];
  int pid;
  int cpu_usage;
  int mem_usage;
  int state;
} ProcessInfo;

ProcessInfo getProcessInfo(int pid) {
  ProcessInfo pi;

  memset(&pi, 0, sizeof(ProcessInfo));

  pi.pid = pid;

  sprintf(pi.name, "/proc/%d/stat", pid);
  FILE* fstat = fopen(pi.name, "r");
  fscanf(fstat, "%s %d %d %d %d", pi.name, &pi.cpu_usage, &pi.mem_usage, &pi.state);
  fclose(fstat);

  return pi;
}

int main() {
  int i, pid, total_cpu_usage = 0, total_mem_usage = 0;
  ProcessInfo processes[MAX_PROC_NUM];

  for (i = 0; i < MAX_PROC_NUM; i++) {
    processes[i].name[0] = '\0';
  }

  // Get process information for all processes
  for (i = 0; i < getpid() && (pid = fork()) != -1; i++) {
    processes[i] = getProcessInfo(pid);
  }

  // Calculate total CPU usage
  for (i = 0; processes[i].name[0] != '\0'; i++) {
    total_cpu_usage += processes[i].cpu_usage;
  }

  // Calculate total memory usage
  for (i = 0; processes[i].name[0] != '\0'; i++) {
    total_mem_usage += processes[i].mem_usage;
  }

  // Print results
  printf("Total CPU usage: %d%%", total_cpu_usage);
  printf("\nTotal memory usage: %d KB", total_mem_usage);

  return 0;
}