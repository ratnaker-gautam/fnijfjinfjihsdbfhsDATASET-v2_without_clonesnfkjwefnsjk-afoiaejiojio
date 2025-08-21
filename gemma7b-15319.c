//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: realistic
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main() {
  char filename[] = "/proc/stat";
  FILE *fp;
  char line[1024];
  char user[256], system[256], idle[256], total[256];
  int user_ticks, system_ticks, idle_ticks, total_ticks;
  time_t t1, t2, t3;
  double cpu_usage;

  fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  // Parse the file and extract the user, system, and idle ticks
  while (fgets(line, 1024, fp) != NULL) {
    if (line[0] == 'u') {
      user_ticks = atoi(&line[13]);
    } else if (line[0] == 's') {
      system_ticks = atoi(&line[13]);
    } else if (line[0] == 'i') {
      idle_ticks = atoi(&line[13]);
    }
  }

  fclose(fp);

  // Calculate the total number of ticks
  total_ticks = user_ticks + system_ticks + idle_ticks;

  // Calculate the CPU usage
  cpu_usage = (double)(user_ticks * 100) / total_ticks;

  // Print the CPU usage
  printf("CPU usage: %.2f%%", cpu_usage);

  // Calculate the time interval
  t1 = time(NULL);
  t2 = t1 + 1;
  t3 = time(NULL);

  // Calculate the time spent on each task
  user_ticks = atoi(&line[13]);
  system_ticks = atoi(&line[13]);
  idle_ticks = atoi(&line[13]);

  // Calculate the time spent on each task as a percentage of the total time
  double user_time = (double)user_ticks * 100 / total_ticks;
  double system_time = (double)system_ticks * 100 / total_ticks;
  double idle_time = (double)idle_ticks * 100 / total_ticks;

  // Print the time spent on each task
  printf("\nTime spent on each task:");
  printf("\n  - User time: %.2f%%", user_time);
  printf("\n  - System time: %.2f%%", system_time);
  printf("\n  - Idle time: %.2f%%", idle_time);

  return 0;
}