//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Traffic Light Controller
void traffic_light_controller() {
  // Initialize the traffic light status
  int red = 1;
  int yellow = 0;
  int green = 0;

  // Set the initial delay
  int delay = 5;

  // Loop until the timer reaches the delay
  while (delay > 0) {
    // Turn on the red light
    if (red) {
      printf("Red light is on.\n");
    }

    // Turn on the yellow light
    if (yellow) {
      printf("Yellow light is on.\n");
    }

    // Turn on the green light
    if (green) {
      printf("Green light is on.\n");
    }

    // Increment the timer
    delay--;

    // Sleep for a while
    sleep(1);
  }

  // Reset the traffic light status
  red = 0;
  yellow = 1;
  green = 0;

  // Set the timer delay
  delay = 2;

  // Loop until the timer reaches the delay
  while (delay > 0) {
    // Turn on the red light
    if (red) {
      printf("Red light is on.\n");
    }

    // Turn on the yellow light
    if (yellow) {
      printf("Yellow light is on.\n");
    }

    // Turn on the green light
    if (green) {
      printf("Green light is on.\n");
    }

    // Increment the timer
    delay--;

    // Sleep for a while
    sleep(1);
  }

  // Reset the traffic light status
  red = 0;
  yellow = 0;
  green = 1;

  // Set the timer delay
  delay = 3;

  // Loop until the timer reaches the delay
  while (delay > 0) {
    // Turn on the red light
    if (red) {
      printf("Red light is on.\n");
    }

    // Turn on the yellow light
    if (yellow) {
      printf("Yellow light is on.\n");
    }

    // Turn on the green light
    if (green) {
      printf("Green light is on.\n");
    }

    // Increment the timer
    delay--;

    // Sleep for a while
    sleep(1);
  }
}

int main() {
  traffic_light_controller();

  return 0;
}