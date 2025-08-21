//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <sys/sysinfo.h>

#define MAX_PROC_NUM 1024

typedef struct ProcessInfo {
  char name[256];
  int pid;
  long memory_usage;
  long cpu_usage;
} ProcessInfo;

ProcessInfo getProcessInfo(int pid) {
  ProcessInfo info;
  FILE *fp;
  char buffer[2048];

  sprintf(buffer, "/proc/%d/stat", pid);
  fp = fopen(buffer, "r");

  fscanf(fp, "%s %d %ld %ld", info.name, &info.pid, &info.memory_usage, &info.cpu_usage);

  fclose(fp);

  return info;
}

int main() {
  int i, total_processes = 0, pid_array[MAX_PROC_NUM];

  ProcessInfo process_info[MAX_PROC_NUM];

  system("pid -e > pid_list.txt");

  FILE *fp = fopen("pid_list.txt", "r");

  if (fp) {
    char line[256];
    while (fgets(line, 256, fp) != NULL) {
      pid_array[total_processes++] = atoi(line);
    }
  }

  for (i = 0; i < total_processes; i++) {
    process_info[i] = getProcessInfo(pid_array[i]);
  }

  for (i = 0; i < total_processes; i++) {
    printf("Process name: %s\n", process_info[i].name);
    printf("Process ID: %d\n", process_info[i].pid);
    printf("Memory usage: %ld KB\n", process_info[i].memory_usage);
    printf("CPU usage: %ld%%\n", process_info[i].cpu_usage);
    printf("\n");
  }

  return 0;
}