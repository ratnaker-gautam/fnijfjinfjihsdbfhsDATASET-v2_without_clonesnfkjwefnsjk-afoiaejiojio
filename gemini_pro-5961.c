//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot directions
enum direction {
  UP,
  DOWN,
  LEFT,
  RIGHT
};

// Robot state
struct robot {
  int x;
  int y;
  enum direction dir;
};

// Initialize the robot
void init_robot(struct robot *r) {
  r->x = 0;
  r->y = 0;
  r->dir = UP;
}

// Move the robot forward
void move_forward(struct robot *r) {
  switch (r->dir) {
    case UP:
      r->y++;
      break;
    case DOWN:
      r->y--;
      break;
    case LEFT:
      r->x--;
      break;
    case RIGHT:
      r->x++;
      break;
  }
}

// Turn the robot left
void turn_left(struct robot *r) {
  switch (r->dir) {
    case UP:
      r->dir = LEFT;
      break;
    case DOWN:
      r->dir = RIGHT;
      break;
    case LEFT:
      r->dir = DOWN;
      break;
    case RIGHT:
      r->dir = UP;
      break;
  }
}

// Turn the robot right
void turn_right(struct robot *r) {
  switch (r->dir) {
    case UP:
      r->dir = RIGHT;
      break;
    case DOWN:
      r->dir = LEFT;
      break;
    case LEFT:
      r->dir = UP;
      break;
    case RIGHT:
      r->dir = DOWN;
      break;
  }
}

// Print the robot's position
void print_robot(struct robot *r) {
  printf("The robot is at (%d, %d)\n", r->x, r->y);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a robot
  struct robot r;
  init_robot(&r);

  // Move the robot around randomly
  for (int i = 0; i < 100; i++) {
    int move = rand() % 4;
    switch (move) {
      case 0:
        move_forward(&r);
        break;
      case 1:
        turn_left(&r);
        break;
      case 2:
        turn_right(&r);
        break;
    }
  }

  // Print the robot's final position
  print_robot(&r);

  return 0;
}