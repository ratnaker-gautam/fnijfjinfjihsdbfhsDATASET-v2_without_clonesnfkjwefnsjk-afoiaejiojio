//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Define traffic light signals
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the direction of traffic flow
#define EAST 0
#define WEST 1
#define NORTH 2
#define SOUTH 3

// Define the number of lanes
#define LEFT 0
#define RIGHT 1
#define STRAIGHT 2

// Traffic light control function
void control_traffic_light(int signal, int direction, int lanes)
{
  switch (signal)
  {
    case RED:
      printf("Traffic light is red. Vehicles stopped.\n");
      break;
    case YELLOW:
      printf("Traffic light is yellow. Vehicles preparing to move.\n");
      break;
    case GREEN:
      printf("Traffic light is green. Vehicles moving.\n");
      break;
  }

  switch (direction)
  {
    case EAST:
      printf("Vehicles moving east.\n");
      break;
    case WEST:
      printf("Vehicles moving west.\n");
      break;
    case NORTH:
      printf("Vehicles moving north.\n");
      break;
    case SOUTH:
      printf("Vehicles moving south.\n");
      break;
  }

  switch (lanes)
  {
    case LEFT:
      printf("Vehicles moving left.\n");
      break;
    case RIGHT:
      printf("Vehicles moving right.\n");
      break;
    case STRAIGHT:
      printf("Vehicles moving straight.\n");
      break;
  }
}

int main()
{
  // Control traffic light
  control_traffic_light(RED, EAST, STRAIGHT);

  // Control traffic light
  control_traffic_light(YELLOW, WEST, LEFT);

  // Control traffic light
  control_traffic_light(GREEN, SOUTH, RIGHT);

  return 0;
}