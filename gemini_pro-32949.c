//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot movement directions
enum Direction { NORTH, EAST, SOUTH, WEST };

// Robot state
struct Robot {
  int x;
  int y;
  enum Direction direction;
};

// Initialize robot with random position and direction
void initRobot(struct Robot *robot) {
  // Set random position within a 10x10 grid
  robot->x = rand() % 10;
  robot->y = rand() % 10;

  // Set random direction
  robot->direction = rand() % 4;
}

// Display robot's position and direction
void displayRobot(const struct Robot *robot) {
  char *directions[] = { "NORTH", "EAST", "SOUTH", "WEST" };

  printf("Robot's position: (%d, %d)\n", robot->x, robot->y);
  printf("Robot's direction: %s\n", directions[robot->direction]);
}

// Move robot forward in its current direction
void moveForward(struct Robot *robot) {
  switch (robot->direction) {
    case NORTH:
      robot->y++;
      break;
    case EAST:
      robot->x++;
      break;
    case SOUTH:
      robot->y--;
      break;
    case WEST:
      robot->x--;
      break;
  }
}

// Turn robot left or right
void turn(struct Robot *robot, int direction) {
  // Turn left
  if (direction == 0) {
    robot->direction = (robot->direction - 1) % 4;
    if (robot->direction < 0) {
      robot->direction = 3;
    }
  }
  // Turn right
  else {
    robot->direction = (robot->direction + 1) % 4;
  }
}

int main() {
  // Initialize random seed
  srand(time(NULL));

  // Create a robot
  struct Robot robot;
  initRobot(&robot);

  // Display initial state
  printf("Initial state:\n");
  displayRobot(&robot);

  // Get user input for movement commands
  char command;
  printf("\nEnter movement commands (f: forward, l: left, r: right, q: quit): ");

  // Process user input
  while ((command = getchar()) != 'q') {
    switch (command) {
      case 'f':
        moveForward(&robot);
        break;
      case 'l':
        turn(&robot, 0);
        break;
      case 'r':
        turn(&robot, 1);
        break;
      default:
        printf("Invalid command. Please try again.\n");
        break;
    }

    // Display updated state
    printf("\nUpdated state:\n");
    displayRobot(&robot);
  }

  // Exit program
  printf("\nExiting program.\n");
  return 0;
}