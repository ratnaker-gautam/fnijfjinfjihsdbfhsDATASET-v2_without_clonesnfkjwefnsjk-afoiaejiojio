//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <sys/statvfs.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <string.h>

#define MAX_PROCESSES 1024

typedef struct {
  pid_t pid;
  char name[16];
  int status;
} process_t;

void print_processes(process_t *processes, int num_processes) {
  for (int i = 0; i < num_processes; i++) {
    printf("%d %s\n", processes[i].pid, processes[i].name);
  }
}

int get_process_name(pid_t pid, char *name) {
  sprintf(name, "%d", pid);
  return 0;
}

int main(int argc, char *argv[]) {
  int num_processes = 0;
  process_t *processes = (process_t *)malloc(MAX_PROCESSES * sizeof(process_t));

  FILE *fp = fopen("/proc/self/status", "r");
  if (fp == NULL) {
    printf("Error opening /proc/self/status\n");
    exit(1);
  }

  char line[1024];
  while (fgets(line, sizeof(line), fp)!= NULL) {
    if (strncmp(line, "VmSize:", 7) == 0) {
      sscanf(line, "VmSize: %*d kB", &processes[num_processes].status);
      get_process_name(getpid(), processes[num_processes].name);
      num_processes++;
    }
  }
  fclose(fp);

  while (1) {
    sleep(1);

    for (int i = 0; i < num_processes; i++) {
      sprintf(line, "/proc/%s/status", processes[i].name);
      fp = fopen(line, "r");
      if (fp == NULL) {
        printf("Error opening /proc/%s/status\n", processes[i].name);
        exit(1);
      }

      while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "VmSize:", 7) == 0) {
          sscanf(line, "VmSize: %d kB", &processes[i].status);
        }
      }
      fclose(fp);
    }

    print_processes(processes, num_processes);
  }

  return 0;
}