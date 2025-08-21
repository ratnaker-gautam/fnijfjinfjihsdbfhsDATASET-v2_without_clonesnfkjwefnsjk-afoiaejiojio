//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>

#define MAX_BUFFER_SIZE 4096

typedef struct _CPU_Usage_Data {
  int user, sys, idle, total;
  char buffer[MAX_BUFFER_SIZE];
} CPU_Usage_Data;

CPU_Usage_Data cpu_usage_data;

void calculate_cpu_usage() {
  FILE *fp;
  char line[MAX_BUFFER_SIZE];
  int user, sys, idle, total;

  fp = fopen("/proc/stat", "r");
  if (fp == NULL) {
    return;
  }

  while (fgets(line, MAX_BUFFER_SIZE, fp) != NULL) {
    char *fields[] = {"user", "sys", "idle", "total"};
    for (int i = 0; i < 4; i++) {
      if (strcmp(line, fields[i]) == 0) {
        switch (i) {
          case 0:
            user = atoi(line + 11);
            break;
          case 1:
            sys = atoi(line + 14);
            break;
          case 2:
            idle = atoi(line + 17);
            break;
          case 3:
            total = atoi(line + 20);
            break;
        }
      }
    }
  }

  fclose(fp);

  cpu_usage_data.user = user;
  cpu_usage_data.sys = sys;
  cpu_usage_data.idle = idle;
  cpu_usage_data.total = total;
  strcpy(cpu_usage_data.buffer, line);
}

int main() {
  calculate_cpu_usage();

  printf("CPU Usage Data:\n");
  printf("  - User: %d%%\n", cpu_usage_data.user);
  printf("  - System: %d%%\n", cpu_usage_data.sys);
  printf("  - Idle: %d%%\n", cpu_usage_data.idle);
  printf("  - Total: %d%%\n", cpu_usage_data.total);
  printf("Last Line of /proc/stat:\n");
  printf("%s\n", cpu_usage_data.buffer);

  return 0;
}