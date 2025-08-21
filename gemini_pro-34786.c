//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dimensions of the grid
#define GRID_WIDTH 10
#define GRID_HEIGHT 10

// Define the possible directions the vehicle can move
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

// Define the possible commands the user can enter
#define FORWARD 'f'
#define BACKWARD 'b'
#define LEFT_TURN 'l'
#define RIGHT_TURN 'r'
#define QUIT 'q'

// Define the structure of the vehicle
typedef struct {
  int x;  // The x-coordinate of the vehicle
  int y;  // The y-coordinate of the vehicle
  int direction;  // The direction the vehicle is facing
} Vehicle;

// Initialize the vehicle
void init_vehicle(Vehicle *vehicle) {
  // Place the vehicle in the center of the grid
  vehicle->x = GRID_WIDTH / 2;
  vehicle->y = GRID_HEIGHT / 2;

  // Set the vehicle to face north
  vehicle->direction = UP;
}

// Move the vehicle forward one space
void move_forward(Vehicle *vehicle) {
  // Depending on the direction the vehicle is facing, update its coordinates
  switch (vehicle->direction) {
    case UP:
      vehicle->y--;
      break;
    case DOWN:
      vehicle->y++;
      break;
    case LEFT:
      vehicle->x--;
      break;
    case RIGHT:
      vehicle->x++;
      break;
  }

  // Keep the vehicle within the bounds of the grid
  if (vehicle->x < 0) {
    vehicle->x = GRID_WIDTH - 1;
  } else if (vehicle->x >= GRID_WIDTH) {
    vehicle->x = 0;
  }
  if (vehicle->y < 0) {
    vehicle->y = GRID_HEIGHT - 1;
  } else if (vehicle->y >= GRID_HEIGHT) {
    vehicle->y = 0;
  }
}

// Turn the vehicle left or right
void turn(Vehicle *vehicle, int direction) {
  // Update the direction the vehicle is facing
  vehicle->direction = (vehicle->direction + direction + 4) % 4;
}

// Print the grid with the vehicle's current position
void print_grid(Vehicle *vehicle) {
  // Create a grid of characters to represent the grid
  char grid[GRID_HEIGHT][GRID_WIDTH];

  // Initialize the grid with spaces
  for (int i = 0; i < GRID_HEIGHT; i++) {
    for (int j = 0; j < GRID_WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }

  // Place the vehicle in the grid
  grid[vehicle->y][vehicle->x] = 'V';

  // Print the grid
  for (int i = 0; i < GRID_HEIGHT; i++) {
    for (int j = 0; j < GRID_WIDTH; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

// Get the next command from the user
char get_command() {
  char command;

  // Prompt the user for a command
  printf("Enter a command (f, b, l, r, q): ");

  // Get the command from the user
  scanf(" %c", &command);

  return command;
}

// Simulate the remote control vehicle
void simulate_vehicle() {
  // Initialize the vehicle
  Vehicle vehicle;
  init_vehicle(&vehicle);

  // Print the initial grid
  print_grid(&vehicle);

  // Get the next command from the user
  char command;
  do {
    command = get_command();

    // Move the vehicle or turn it based on the command
    switch (command) {
      case FORWARD:
        move_forward(&vehicle);
        break;
      case BACKWARD:
        move_forward(&vehicle);
        move_forward(&vehicle);
        move_forward(&vehicle);
        break;
      case LEFT_TURN:
        turn(&vehicle, -1);
        break;
      case RIGHT_TURN:
        turn(&vehicle, 1);
        break;
    }

    // Print the updated grid
    print_grid(&vehicle);
  } while (command != QUIT);
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate the remote control vehicle
  simulate_vehicle();

  return 0;
}