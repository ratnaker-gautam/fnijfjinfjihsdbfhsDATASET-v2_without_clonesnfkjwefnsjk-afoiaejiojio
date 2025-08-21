//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/types.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

volatile int current_light = RED_LIGHT;

void change_light(int sig) {
  if (current_light == RED_LIGHT) {
    current_light = GREEN_LIGHT;
  } else if (current_light == GREEN_LIGHT) {
    current_light = YELLOW_LIGHT;
  } else if (current_light == YELLOW_LIGHT) {
    current_light = RED_LIGHT;
  }
}

int main() {
  pid_t pid = fork();

  if (pid == 0) {
    // Child process: Traffic light controller
    while (1) {
      sleep(1);
      kill(getppid(), SIGUSR1);
    }
  } else {
    // Parent process: Traffic light display
    signal(SIGUSR1, change_light);
    while (1) {
      switch (current_light) {
        case RED_LIGHT:
          printf("RED\n");
          break;
        case YELLOW_LIGHT:
          printf("YELLOW\n");
          break;
        case GREEN_LIGHT:
          printf("GREEN\n");
          break;
      }
      fflush(stdout);
      sleep(1);
    }
  }

  return 0;
}