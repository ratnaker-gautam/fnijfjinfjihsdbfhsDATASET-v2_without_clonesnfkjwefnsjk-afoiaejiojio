//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: random
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <time.h>

void handle_traffic(int signum);

int main(int argc, char **argv)
{
  char c;
  const char *lights[] = {"Red", "Yellow", "Green"};
  int light_index = 0;
  int count = 0;
  time_t start_time;
  struct tm *start_tm;
  int duration;

  start_time = time(NULL);
  start_tm = localtime(&start_time);
  duration = 10;

  if (signal(SIGINT, handle_traffic) == SIG_ERR)
  {
    perror("signal");
    return 1;
  }

  while (1)
  {
    time_t current_time = time(NULL);
    struct tm *current_tm = localtime(&current_time);

    if (difftime(current_time, start_time) >= duration)
    {
      ++light_index;
      if (light_index == 3)
        light_index = 0;

      printf("\nChanging light to %s\n", lights[light_index]);
      start_time = current_time;
    }

    printf("\r%s", lights[light_index]);
    fflush(stdout);
    sleep(1);
  }

  return 0;
}

void handle_traffic(int signum)
{
  printf("\nCaught signal %d\n", signum);
  exit(0);
}