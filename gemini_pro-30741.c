//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define OFF_LIGHT 3

#define ROAD_A 0
#define ROAD_B 1
#define ROAD_C 2
#define ROAD_D 3

#define NUM_ROADS 4

#define MIN_GREEN_TIME 5
#define MAX_GREEN_TIME 10

char *traffic_light_states[] = {"RED", "YELLOW", "GREEN", "OFF"};

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a traffic light controller
  struct traffic_light_controller {
    int state;            // The current state of the traffic light
    int green_time;       // The amount of time the green light has been on
    int total_green_time; // The total amount of time the green light has been on
    int road;             // The road that currently has the green light
  } controller;

  controller.state = RED_LIGHT;
  controller.green_time = 0;
  controller.total_green_time = 0;
  controller.road = ROAD_A;

  // Run the traffic light controller
  while (true) {
    // Update the state of the traffic light
    switch (controller.state) {
    case RED_LIGHT:
      // If the green light has been on for long enough, switch to the yellow light
      if (controller.green_time >= MIN_GREEN_TIME) {
        controller.state = YELLOW_LIGHT;
      }
      break;
    case YELLOW_LIGHT:
      // If the yellow light has been on for 1 second, switch to the green light
      sleep(1);
      controller.state = GREEN_LIGHT;
      break;
    case GREEN_LIGHT:
      // If the green light has been on for long enough, switch to the red light
      if (controller.green_time >= MAX_GREEN_TIME) {
        controller.state = RED_LIGHT;
      }
      break;
    case OFF_LIGHT:
      // If the traffic light is off, do nothing
      break;
    }

    // Update the green time
    if (controller.state == GREEN_LIGHT) {
      controller.green_time++;
      controller.total_green_time++;
    } else {
      controller.green_time = 0;
    }

    // Update the road that has the green light
    if (controller.state == GREEN_LIGHT) {
      controller.road = (controller.road + 1) % NUM_ROADS;
    }

    // Print the state of the traffic light
    printf("Traffic light state: %s\n", traffic_light_states[controller.state]);
    printf("Green time: %d seconds\n", controller.green_time);
    printf("Total green time: %d seconds\n", controller.total_green_time);
    printf("Road with green light: %d\n", controller.road);
    printf("\n");

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}