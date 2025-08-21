//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/sysctl.h>

#define MAX_PROC 10

int main() {
  char hostname[256];
  gethostname(hostname, 256);

  FILE *fp = fopen("/proc/stat", "r");
  if (fp == NULL) {
    perror("Error opening proc/stat");
    exit(1);
  }

  char line[1024];
  int i, j, k, total_procs = 0;
  while (fgets(line, 1024, fp) != NULL) {
    if (line[0] == 'c') {
      total_procs++;
    }
  }

  fclose(fp);

  int proc_usage[MAX_PROC];
  for (i = 0; i < MAX_PROC; i++) {
    proc_usage[i] = 0;
  }

  fp = fopen("/proc/stat", "r");
  if (fp == NULL) {
    perror("Error opening proc/stat");
    exit(1);
  }

  while (fgets(line, 1024, fp) != NULL) {
    if (line[0] == 'c') {
      i = atoi(&line[1]) - 1;
      j = atoi(&line[5]) - 1;
      proc_usage[i] = j;
    }
  }

  fclose(fp);

  printf("Host: %s\n", hostname);
  printf("Total processes: %d\n", total_procs);
  printf("Process usage:\n");
  for (i = 0; i < MAX_PROC; i++) {
    printf("Process %d: %d%% CPU usage\n", i + 1, proc_usage[i]);
  }

  return 0;
}