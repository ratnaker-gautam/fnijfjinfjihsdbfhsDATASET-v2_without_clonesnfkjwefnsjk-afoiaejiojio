//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot's position and orientation
int x = 0, y = 0, orientation = 0; // 0: North, 1: East, 2: South, 3: West

// Initialize the robot
void init_robot() {
  x = 0;
  y = 0;
  orientation = 0;
}

// Move the robot forward
void move_forward() {
  switch (orientation) {
    case 0: // North
      y++;
      break;
    case 1: // East
      x++;
      break;
    case 2: // South
      y--;
      break;
    case 3: // West
      x--;
      break;
  }
}

// Turn the robot left
void turn_left() {
  orientation = (orientation + 3) % 4;
}

// Turn the robot right
void turn_right() {
  orientation = (orientation + 1) % 4;
}

// Print the robot's position and orientation
void print_robot() {
  printf("Robot's position: (%d, %d)\n", x, y);
  printf("Robot's orientation: ");
  switch (orientation) {
    case 0:
      printf("North\n");
      break;
    case 1:
      printf("East\n");
      break;
    case 2:
      printf("South\n");
      break;
    case 3:
      printf("West\n");
      break;
  }
}

// Main function
int main() {
  // Initialize random seed
  srand(time(NULL));

  // Initialize the robot
  init_robot();

  // Generate a random sequence of movements
  int num_movements = rand() % 100;
  for (int i = 0; i < num_movements; i++) {
    // Generate a random movement
    int movement = rand() % 4;

    // Perform the movement
    switch (movement) {
      case 0: // Move forward
        move_forward();
        break;
      case 1: // Turn left
        turn_left();
        break;
      case 2: // Turn right
        turn_right();
        break;
      case 3: // Print the robot's position and orientation
        print_robot();
        break;
    }
  }

  // Print the final robot's position and orientation
  print_robot();

  return 0;
}