//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
  printf("Welcome to the Traffic Light Controller!\n");
  printf("Let's make the traffic flow smoothly!\n");

  // Define the traffic light colors
  enum colors {
    RED = 1,
    YELLOW = 2,
    GREEN = 3
  };

  // Initialize the traffic light states
  int red_state = 0;
  int yellow_state = 0;
  int green_state = 0;

  // Set the initial traffic light state to red
  int current_state = RED;

  // Define the traffic light cycle
  int cycle_time = 10;  // in seconds

  // Run the traffic light controller loop
  while (1) {
    // Check the current state of the traffic light
    switch (current_state) {
      case RED:
        printf("The traffic light is now red.\n");
        for (int i = 0; i < 5; i++) {
          sleep(1);
          printf("%d seconds remaining in red.\n", 5 - i);
        }
        red_state++;
        if (red_state >= cycle_time) {
          current_state = YELLOW;
          red_state = 0;
        }
        break;

      case YELLOW:
        printf("The traffic light is now yellow.\n");
        for (int i = 0; i < 3; i++) {
          sleep(1);
          printf("%d seconds remaining in yellow.\n", 3 - i);
        }
        yellow_state++;
        if (yellow_state >= 3) {
          current_state = GREEN;
          yellow_state = 0;
        }
        break;

      case GREEN:
        printf("The traffic light is now green.\n");
        for (int i = 0; i < 7; i++) {
          sleep(1);
          printf("%d seconds remaining in green.\n", 7 - i);
        }
        green_state++;
        if (green_state >= cycle_time) {
          current_state = RED;
          green_state = 0;
        }
        break;
    }
  }

  return 0;
}