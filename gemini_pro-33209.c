//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the car's speed and turn rate.
#define SPEED 5
#define TURN_RATE 0.2

// Define the size of the arena.
#define ARENA_WIDTH 100
#define ARENA_HEIGHT 100

// Define the car's position and orientation.
int car_x = 50;
int car_y = 50;
double car_theta = 0;

// Define the remote control commands.
enum {
  FORWARD,
  BACKWARD,
  LEFT,
  RIGHT,
  STOP
};

// Define the main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Create the arena.
  char arena[ARENA_WIDTH][ARENA_HEIGHT];
  for (int i = 0; i < ARENA_WIDTH; i++) {
    for (int j = 0; j < ARENA_HEIGHT; j++) {
      arena[i][j] = ' ';
    }
  }

  // Place the car in the arena.
  arena[car_x][car_y] = '*';

  // Main loop.
  while (1) {
    // Get the remote control command.
    int command;
    printf("Enter command (forward, backward, left, right, stop): ");
    scanf("%d", &command);

    // Perform the command.
    switch (command) {
      case FORWARD:
        car_x += SPEED * cos(car_theta);
        car_y += SPEED * sin(car_theta);
        break;
      case BACKWARD:
        car_x -= SPEED * cos(car_theta);
        car_y -= SPEED * sin(car_theta);
        break;
      case LEFT:
        car_theta -= TURN_RATE;
        break;
      case RIGHT:
        car_theta += TURN_RATE;
        break;
      case STOP:
        break;
    }

    // Check if the car has hit a wall.
    if (car_x < 0 || car_x >= ARENA_WIDTH || car_y < 0 || car_y >= ARENA_HEIGHT) {
      printf("You hit a wall!\n");
      break;
    }

    // Update the arena.
    arena[car_x][car_y] = '*';

    // Print the arena.
    for (int i = 0; i < ARENA_WIDTH; i++) {
      for (int j = 0; j < ARENA_HEIGHT; j++) {
        printf("%c", arena[i][j]);
      }
      printf("\n");
    }
  }

  return 0;
}