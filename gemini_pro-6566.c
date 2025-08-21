//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the traffic light colors
#define RED_COLOR "\033[31m"
#define YELLOW_COLOR "\033[33m"
#define GREEN_COLOR "\033[32m"
#define RESET_COLOR "\033[0m"

// Define the traffic light duration
#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5

// Define the traffic light PID file
#define PID_FILE "/var/run/traffic_light_controller.pid"

// Declare the global variables
int state = RED;
int pid;

// Declare the signal handlers
void handle_sigterm(int signum) {
  printf("\nReceived SIGTERM, exiting\n");
  unlink(PID_FILE);
  exit(0);
}

void handle_sigusr1(int signum) {
  printf("\nReceived SIGUSR1, changing to RED state\n");
  state = RED;
}

void handle_sigusr2(int signum) {
  printf("\nReceived SIGUSR2, changing to YELLOW state\n");
  state = YELLOW;
}

void handle_sigcont(int signum) {
  printf("\nReceived SIGCONT, continuing\n");
  state = GREEN;
}

int main() {
  // Create a child process to run the traffic light controller
  pid = fork();
  if (pid == 0) {
    // Child process

    // Create a PID file
    FILE *pid_file = fopen(PID_FILE, "w");
    if (pid_file == NULL) {
      perror("fopen");
      exit(1);
    }
    fprintf(pid_file, "%d\n", getpid());
    fclose(pid_file);

    // Register the signal handlers
    signal(SIGTERM, handle_sigterm);
    signal(SIGUSR1, handle_sigusr1);
    signal(SIGUSR2, handle_sigusr2);
    signal(SIGCONT, handle_sigcont);

    // Loop forever, changing the traffic light state every second
    while (1) {
      switch (state) {
        case RED:
          printf(RED_COLOR "RED" RESET_COLOR "\n");
          sleep(RED_DURATION);
          state = YELLOW;
          break;
        case YELLOW:
          printf(YELLOW_COLOR "YELLOW" RESET_COLOR "\n");
          sleep(YELLOW_DURATION);
          state = GREEN;
          break;
        case GREEN:
          printf(GREEN_COLOR "GREEN" RESET_COLOR "\n");
          sleep(GREEN_DURATION);
          state = RED;
          break;
      }
    }
  } else if (pid > 0) {
    // Parent process

    // Wait for the child process to exit
    waitpid(pid, NULL, 0);

    // Delete the PID file
    unlink(PID_FILE);

    // Print a message to indicate that the traffic light controller has exited
    printf("\nTraffic light controller exited\n");
  } else {
    // Error creating the child process
    perror("fork");
    exit(1);
  }

  return 0;
}