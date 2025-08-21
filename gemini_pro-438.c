//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot's current position
int x, y;

// Robot's target position
int target_x, target_y;

// Map of the environment
char map[100][100];

// Function to initialize the robot's position and the map
void init() {
  // Initialize the robot's position
  x = 0;
  y = 0;

  // Initialize the target position
  target_x = 99;
  target_y = 99;

  // Initialize the map
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      map[i][j] = '.';
    }
  }

  // Set the robot's starting position on the map
  map[x][y] = 'R';

  // Set the target position on the map
  map[target_x][target_y] = 'T';
}

// Function to print the map
void print_map() {
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }
}

// Function to move the robot
void move_robot(int direction) {
  // Check if the robot can move in the specified direction
  if (direction == 'N' && y > 0 && map[x][y - 1] != '#') {
    // Move the robot north
    y--;
  } else if (direction == 'E' && x < 99 && map[x + 1][y] != '#') {
    // Move the robot east
    x++;
  } else if (direction == 'S' && y < 99 && map[x][y + 1] != '#') {
    // Move the robot south
    y++;
  } else if (direction == 'W' && x > 0 && map[x - 1][y] != '#') {
    // Move the robot west
    x--;
  }

  // Update the robot's position on the map
  map[x][y] = 'R';
}

// Function to check if the robot has reached the target
int reached_target() {
  return x == target_x && y == target_y;
}

// Main function
int main() {
  // Initialize the robot and the map
  init();

  // Print the initial state of the robot and the map
  printf("Initial state of the robot and the map:\n");
  print_map();

  // Randomly generate a path for the robot to follow
  srand(time(NULL));
  char path[100];
  for (int i = 0; i < 100; i++) {
    path[i] = "NESW"[rand() % 4];
  }

  // Robot moves until reaching the target
  int count = 0; // Tracks the step of movement.
  while (!reached_target()) {
    // Move the robot in the next direction in the path
    move_robot(path[count]);
    count++;

    // Print the current state of the robot and the map
    printf("\nStep %d:\n", count);
    print_map();
  }
  printf("\nNumber of steps: %d\n", count); // Prints the final step count.
  printf("\nThe robot has reached the target!\n");

  return 0;
}