//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: mind-bending
// Traffic Light Controller with a Twist

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Light enumeration
typedef enum {
  RED,
  YELLOW,
  GREEN
} LightColor;

// Road enumeration
typedef enum {
  NORTH_SOUTH,
  EAST_WEST
} Road;

// Light state structure
typedef struct {
  LightColor color;
  int time_remaining;
} LightState;

// Global variables
LightState north_south_light;
LightState east_west_light;

// Function to initialize the light states
void init_lights(void) {
  north_south_light.color = GREEN;
  north_south_light.time_remaining = 5;
  east_west_light.color = RED;
  east_west_light.time_remaining = 0;
}

// Function to update the light states
void update_lights(void) {
  // Decrement the time remaining for both lights
  north_south_light.time_remaining--;
  east_west_light.time_remaining--;

  // If the time for the north-south light has expired, change it to yellow
  if (north_south_light.time_remaining == 0) {
    north_south_light.color = YELLOW;
  }

  // If the time for the east-west light has expired, change it to yellow
  if (east_west_light.time_remaining == 0) {
    east_west_light.color = YELLOW;
  }

  // If the north-south light is yellow, change it to red
  if (north_south_light.color == YELLOW) {
    north_south_light.time_remaining = 5;
    north_south_light.color = RED;
  }

  // If the east-west light is yellow, change it to green
  if (east_west_light.color == YELLOW) {
    east_west_light.time_remaining = 5;
    east_west_light.color = GREEN;
  }
}

// Function to display the light states
void display_lights(void) {
  // Clear the screen
  system("clear");

  // Display the light states
  printf("North-South Light: %s\n", north_south_light.color == GREEN ? "Green" : (north_south_light.color == YELLOW ? "Yellow" : "Red"));
  printf("East-West Light: %s\n", east_west_light.color == GREEN ? "Green" : (east_west_light.color == YELLOW ? "Yellow" : "Red"));
}

// Main function
int main(void) {
  // Initialize the light states
  init_lights();

  // Loop forever
  while (1) {
    // Update the light states
    update_lights();

    // Display the light states
    display_lights();

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}