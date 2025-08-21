//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: optimized
// Traffic Light Controller Program
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

volatile int current_state = RED;

void sig_handler(int signo) {
  if (signo == SIGUSR1) {
    if (current_state == RED) {
      current_state = GREEN;
    } else if (current_state == GREEN) {
      current_state = YELLOW;
    } else if (current_state == YELLOW) {
      current_state = RED;
    }
  }
}

int main() {
  signal(SIGUSR1, sig_handler);
  while (1) {
    printf("Current state: %d\n", current_state);
    if (current_state == RED) {
      // Turn red light on
      printf("Turn red light on\n");
      sleep(5);
      // Turn red light off
      printf("Turn red light off\n");
      sleep(5);
    } else if (current_state == YELLOW) {
      // Turn yellow light on
      printf("Turn yellow light on\n");
      sleep(2);
      // Turn yellow light off
      printf("Turn yellow light off\n");
      sleep(2);
    } else if (current_state == GREEN) {
      // Turn green light on
      printf("Turn green light on\n");
      sleep(10);
      // Turn green light off
      printf("Turn green light off\n");
      sleep(10);
    }
  }
  return 0;
}