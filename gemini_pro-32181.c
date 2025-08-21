//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the states of the traffic light
#define STATE_RED 0
#define STATE_YELLOW 1
#define STATE_GREEN 2

// Define the actions to take in each state
#define ACTION_STOP 0
#define ACTION_PREPARE 1
#define ACTION_GO 2

// Define the duration of each state (in seconds)
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Define the GPIO pins used to control the traffic light
#define RED_PIN 17
#define YELLOW_PIN 27
#define GREEN_PIN 22

// Set up the GPIO pins
void setupGPIO() {
  // Export the GPIO pins
  system("echo 17 > /sys/class/gpio/export");
  system("echo 27 > /sys/class/gpio/export");
  system("echo 22 > /sys/class/gpio/export");

  // Set the GPIO pins to output mode
  system("echo out > /sys/class/gpio/gpio17/direction");
  system("echo out > /sys/class/gpio/gpio27/direction");
  system("echo out > /sys/class/gpio/gpio22/direction");

  // Set the initial state of the traffic light to red
  system("echo 0 > /sys/class/gpio/gpio17/value");
  system("echo 0 > /sys/class/gpio/gpio27/value");
  system("echo 1 > /sys/class/gpio/gpio22/value");
}

// Clean up the GPIO pins
void cleanupGPIO() {
  // Unexport the GPIO pins
  system("echo 17 > /sys/class/gpio/unexport");
  system("echo 27 > /sys/class/gpio/unexport");
  system("echo 22 > /sys/class/gpio/unexport");
}

// Run the traffic light controller
void runTrafficLightController() {
  int state = STATE_RED;
  int action = ACTION_STOP;
  int counter = 0;

  while (1) {
    // Increment the counter
    counter++;

    // Check if the counter has reached the end of the current state
    if (counter == RED_DURATION && state == STATE_RED) {
      state = STATE_YELLOW;
      action = ACTION_PREPARE;
      counter = 0;
    } else if (counter == YELLOW_DURATION && state == STATE_YELLOW) {
      state = STATE_GREEN;
      action = ACTION_GO;
      counter = 0;
    } else if (counter == GREEN_DURATION && state == STATE_GREEN) {
      state = STATE_RED;
      action = ACTION_STOP;
      counter = 0;
    }

    // Take the appropriate action
    switch (action) {
      case ACTION_STOP:
        system("echo 1 > /sys/class/gpio/gpio17/value");
        system("echo 0 > /sys/class/gpio/gpio27/value");
        system("echo 0 > /sys/class/gpio/gpio22/value");
        break;
      case ACTION_PREPARE:
        system("echo 1 > /sys/class/gpio/gpio17/value");
        system("echo 1 > /sys/class/gpio/gpio27/value");
        system("echo 0 > /sys/class/gpio/gpio22/value");
        break;
      case ACTION_GO:
        system("echo 0 > /sys/class/gpio/gpio17/value");
        system("echo 0 > /sys/class/gpio/gpio27/value");
        system("echo 1 > /sys/class/gpio/gpio22/value");
        break;
    }

    // Sleep for 1 second
    sleep(1);
  }
}

// Main function
int main() {
  // Set up the GPIO pins
  setupGPIO();

  // Run the traffic light controller
  runTrafficLightController();

  // Clean up the GPIO pins
  cleanupGPIO();

  return 0;
}