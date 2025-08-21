//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <sys/sysinfo.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>

#define NR_PROC 256

typedef struct Process {
  char name[64];
  int ppid;
  long rss;
  long vsize;
  long cpu_time;
  long mem_usage;
} Process;

Process processes[NR_PROC];

void get_process_info() {
  int i = 0;
  for (i = 0; i < NR_PROC; i++) {
    processes[i].name[0] = '\0';
    processes[i].ppid = -1;
    processes[i].rss = -1;
    processes[i].vsize = -1;
    processes[i].cpu_time = -1;
    processes[i].mem_usage = -1;
  }

  FILE *fp = popen("ps -eo pid,command,rss,vsz,cpu,mem", "r");
  char line[256];
  while (fgets(line, 256, fp) != NULL) {
    char *ppid_str = strtok(line, " ");
    processes[i].ppid = atoi(ppid_str);

    char *name_str = strtok(NULL, " ");
    strcpy(processes[i].name, name_str);

    char *rss_str = strtok(NULL, " ");
    processes[i].rss = atoi(rss_str);

    char *vsize_str = strtok(NULL, " ");
    processes[i].vsize = atoi(vsize_str);

    char *cpu_time_str = strtok(NULL, " ");
    processes[i].cpu_time = atoi(cpu_time_str);

    char *mem_usage_str = strtok(NULL, " ");
    processes[i].mem_usage = atoi(mem_usage_str);

    i++;
  }
  pclose(fp);
}

int main() {
  get_process_info();

  int i = 0;
  for (i = 0; i < NR_PROC; i++) {
    if (processes[i].name[0] != '\0') {
      printf("Process: %s\n", processes[i].name);
      printf("  PID: %d\n", processes[i].ppid);
      printf("  RSS: %ld KB\n", processes[i].rss);
      printf("  VSize: %ld KB\n", processes[i].vsize);
      printf("  CPU Time: %ld seconds\n", processes[i].cpu_time);
      printf("  Memory Usage: %ld KB\n", processes[i].mem_usage);
      printf("\n");
    }
  }

  return 0;
}