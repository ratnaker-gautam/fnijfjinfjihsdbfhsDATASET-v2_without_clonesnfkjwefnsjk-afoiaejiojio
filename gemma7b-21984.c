//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/sysctl.h>
#include <string.h>

#define MAX_PROC_NUM 64

typedef struct _CPU_Usage {
  char name[64];
  int user, sys, total;
} CPU_Usage;

CPU_Usage cpu_usage[MAX_PROC_NUM];

void update_cpu_usage() {
  int i;
  FILE *fp;
  char buf[1024];

  for (i = 0; i < MAX_PROC_NUM; i++) {
    cpu_usage[i].user = cpu_usage[i].sys = cpu_usage[i].total = 0;
  }

  fp = fopen("/proc/stat", "r");
  if (fp) {
    while (fgets(buf, 1024, fp) != NULL) {
      char *line = strtok(buf, " ");
      char proc_name[64] = "";

      // Extract process name
      while (line && strncmp(line, " ", line) != 0) {
        strcat(proc_name, line);
        line = strtok(NULL, " ");
      }

      // Extract user, sys, and total CPU usage
      line = strtok(NULL, " ");
      cpu_usage[i].user = atoi(line);
      line = strtok(NULL, " ");
      cpu_usage[i].sys = atoi(line);
      line = strtok(NULL, " ");
      cpu_usage[i].total = atoi(line);
    }
    fclose(fp);
  }
}

int main() {
  update_cpu_usage();

  printf("Process Name\tUser\tSys\tTotal\n");
  printf("----------------------------------------\n");

  for (int i = 0; i < MAX_PROC_NUM; i++) {
    printf("%s\t%d\t%d\t%d\n", cpu_usage[i].name, cpu_usage[i].user, cpu_usage[i].sys, cpu_usage[i].total);
  }

  return 0;
}