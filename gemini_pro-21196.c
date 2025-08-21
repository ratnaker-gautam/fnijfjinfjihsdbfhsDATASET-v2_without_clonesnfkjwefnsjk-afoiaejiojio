//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

// Traffic light states
typedef enum {
  RED,
  YELLOW,
  GREEN
} TrafficLightState;

// Colors
typedef enum {
  OFF,
  RED_COLOR,
  YELLOW_COLOR,
  GREEN_COLOR
} Color;

// Constants
#define DELAY 1000000  // 1 second delay in microseconds

// Function to simulate a traffic light
void traffic_light(int traffic_light_number) {
  TrafficLightState state = RED;
  char *message;

  while (true) {
    // Get the message based on the current state
    switch (state) {
      case RED:
        message = "STOP";
        break;
      case YELLOW:
        message = "CAUTION";
        break;
      case GREEN:
        message = "GO";
        break;
    }

    printf("Traffic light %d: %s\n", traffic_light_number, message);

    // Change the color of the traffic light
    switch (state) {
      case RED:
        printf("\033[0;31m");  // Red color
        usleep(DELAY * 3);
        break;
      case YELLOW:
        printf("\033[0;33m");  // Yellow color
        usleep(DELAY);
        break;
      case GREEN:
        printf("\033[0;32m");  // Green color
        usleep(DELAY * 2);
        break;
    }

    // Reset the color
    printf("\033[0m");

    // Change the state of the traffic light
    state = (state + 1) % 3;

    // Sleep for a short period of time
    usleep(DELAY);
  }
}

// Main function
int main() {
  int traffic_light_number = 1;

  // Create a thread for each traffic light
  pthread_t thread1;
  pthread_create(&thread1, NULL, (void *(*)(void *))traffic_light, &traffic_light_number);

  // Join the threads
  pthread_join(thread1, NULL);

  return 0;
}