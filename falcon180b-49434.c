//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/time.h>
#include <sys/resource.h>

#define NUM_STATS 10

int main() {
  int i, j, k;
  int cpu_count;
  struct rusage usage;
  char *filename;
  FILE *file;
  int file_size;
  char *line;
  int line_size;
  float cpu_percent[NUM_STATS];
  float total_cpu_percent = 0;
  time_t start_time, end_time;
  struct tm *start_tm, *end_tm;
  char start_time_str[80], end_time_str[80];

  cpu_count = sysconf(_SC_NPROCESSORS_ONLN);

  for (i = 0; i < NUM_STATS; i++) {
    cpu_percent[i] = 0;
  }

  start_time = time(NULL);
  start_tm = localtime(&start_time);
  strftime(start_time_str, 80, "%Y-%m-%d %H:%M:%S", start_tm);

  for (i = 0; i < NUM_STATS; i++) {
    getrusage(RUSAGE_SELF, &usage);
    cpu_percent[i] = (float)usage.ru_utime.tv_sec + (float)usage.ru_utime.tv_usec / 1000000;
    total_cpu_percent += cpu_percent[i];
  }

  end_time = time(NULL);
  end_tm = localtime(&end_time);
  strftime(end_time_str, 80, "%Y-%m-%d %H:%M:%S", end_tm);

  printf("CPU Usage Monitor\n");
  printf("--------------------\n");
  printf("Start Time: %s\n", start_time_str);
  printf("End Time: %s\n", end_time_str);
  printf("Total CPU Usage: %.2f%%\n", total_cpu_percent / NUM_STATS * 100);
  printf("\n");

  for (i = 0; i < NUM_STATS; i++) {
    printf("CPU Usage - %d seconds:\n", i+1);
    printf("--------------------\n");
    printf("%.2f%%\n", cpu_percent[i] / (i+1) * 100);
    printf("\n");
  }

  return 0;
}