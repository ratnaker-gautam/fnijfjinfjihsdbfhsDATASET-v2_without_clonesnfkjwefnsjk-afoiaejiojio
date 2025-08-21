//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
  FILE *fp;
  char buf[1024];
  char *p;
  int user, nice, system, idle, iowait, irq, softirq, steal;

  while (1) {
    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
      perror("fopen");
      exit(EXIT_FAILURE);
    }

    fgets(buf, sizeof(buf), fp);
    fclose(fp);

    p = strtok(buf, " ");
    if (p == NULL) {
      fprintf(stderr, "strtok: cpu\n");
      exit(EXIT_FAILURE);
    }
    user = atoi(p);

    p = strtok(NULL, " ");
    if (p == NULL) {
      fprintf(stderr, "strtok: nice\n");
      exit(EXIT_FAILURE);
    }
    nice = atoi(p);

    p = strtok(NULL, " ");
    if (p == NULL) {
      fprintf(stderr, "strtok: system\n");
      exit(EXIT_FAILURE);
    }
    system = atoi(p);

    p = strtok(NULL, " ");
    if (p == NULL) {
      fprintf(stderr, "strtok: idle\n");
      exit(EXIT_FAILURE);
    }
    idle = atoi(p);

    p = strtok(NULL, " ");
    if (p == NULL) {
      fprintf(stderr, "strtok: iowait\n");
      exit(EXIT_FAILURE);
    }
    iowait = atoi(p);

    p = strtok(NULL, " ");
    if (p == NULL) {
      fprintf(stderr, "strtok: irq\n");
      exit(EXIT_FAILURE);
    }
    irq = atoi(p);

    p = strtok(NULL, " ");
    if (p == NULL) {
      fprintf(stderr, "strtok: softirq\n");
      exit(EXIT_FAILURE);
    }
    softirq = atoi(p);

    p = strtok(NULL, " ");
    if (p == NULL) {
      fprintf(stderr, "strtok: steal\n");
      exit(EXIT_FAILURE);
    }
    steal = atoi(p);

    printf("CPU usage: user %d%% nice %d%% system %d%% idle %d%% iowait %d%% irq %d%% softirq %d%% steal %d%%\n",
           user, nice, system, idle, iowait, irq, softirq, steal);

    sleep(1);
  }

  return EXIT_SUCCESS;
}