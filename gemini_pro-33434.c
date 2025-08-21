//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Declare the function to control the traffic light
void controlTrafficLight(int state);

// Declare the main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Set the initial state of the traffic light to RED
  int state = RED;

  // Loop forever
  while (1) {
    // Control the traffic light according to its state
    controlTrafficLight(state);

    // Wait for a random amount of time (between 1 and 5 seconds)
    int waitTime = rand() % 5 + 1;
    sleep(waitTime);

    // Change the state of the traffic light
    if (state == RED) {
      state = GREEN;
    } else if (state == GREEN) {
      state = YELLOW;
    } else if (state == YELLOW) {
      state = RED;
    }
  }

  return 0;
}

// Define the function to control the traffic light
void controlTrafficLight(int state) {
  // Print the state of the traffic light
  switch (state) {
    case RED:
      printf("Red light is on\n");
      break;
    case YELLOW:
      printf("Yellow light is on\n");
      break;
    case GREEN:
      printf("Green light is on\n");
      break;
  }

  // Set the color of the traffic light
  if (state == RED) {
    // Red light
    printf("\033[41m   \033[0m");
  } else if (state == YELLOW) {
    // Yellow light
    printf("\033[43m   \033[0m");
  } else if (state == GREEN) {
    // Green light
    printf("\033[42m   \033[0m");
  }
}