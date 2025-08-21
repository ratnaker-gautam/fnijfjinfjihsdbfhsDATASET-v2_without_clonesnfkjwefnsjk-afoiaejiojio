//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the traffic light duration
#define RED_DURATION 10
#define YELLOW_DURATION 2
#define GREEN_DURATION 8

// Define the traffic light state
int state = RED;

// Define the traffic light time
int time = 0;

// Define the traffic light loop flag
int loop = 1;

// Main function
int main() {
  // Set the traffic light time
  time = RED_DURATION;

  // Traffic light loop
  while (loop) {
    // Display the traffic light state
    printf("Traffic light state: ");
    switch (state) {
      case RED:
        printf("RED\n");
        break;
      case YELLOW:
        printf("YELLOW\n");
        break;
      case GREEN:
        printf("GREEN\n");
        break;
    }

    // Decrement the traffic light time
    time--;

    // Check if the traffic light time has expired
    if (time == 0) {
      // Change the traffic light state
      switch (state) {
        case RED:
          state = GREEN;
          time = GREEN_DURATION;
          break;
        case YELLOW:
          state = RED;
          time = RED_DURATION;
          break;
        case GREEN:
          state = YELLOW;
          time = YELLOW_DURATION;
          break;
      }
    }

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}