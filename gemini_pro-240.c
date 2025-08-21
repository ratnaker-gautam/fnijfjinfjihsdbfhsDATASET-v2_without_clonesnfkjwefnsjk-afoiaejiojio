//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_ROBOTS 100
#define MAX_MOVES 1000
#define MAX_STEPS 100

typedef struct robot {
  int x, y, dir;
  int steps;
} robot;

typedef struct move {
  int dx, dy;
} move;

int main() {
  srand(time(NULL));

  // Initialize robots
  robot robots[MAX_ROBOTS];
  for (int i = 0; i < MAX_ROBOTS; i++) {
    robots[i].x = rand() % 100;
    robots[i].y = rand() % 100;
    robots[i].dir = rand() % 4;
    robots[i].steps = 0;
  }

  // Initialize moves
  move moves[MAX_MOVES];
  for (int i = 0; i < MAX_MOVES; i++) {
    moves[i].dx = rand() % 3 - 1;
    moves[i].dy = rand() % 3 - 1;
  }

  // Main loop
  for (int i = 0; i < MAX_STEPS; i++) {
    // Move robots
    for (int j = 0; j < MAX_ROBOTS; j++) {
      robots[j].x += moves[i].dx;
      robots[j].y += moves[i].dy;

      // Check for collisions
      for (int k = j + 1; k < MAX_ROBOTS; k++) {
        if (robots[j].x == robots[k].x && robots[j].y == robots[k].y) {
          // Collision detected
          robots[j].dir = rand() % 4;
          robots[k].dir = rand() % 4;
        }
      }

      // Wrap around
      if (robots[j].x < 0) robots[j].x = 99;
      if (robots[j].x > 99) robots[j].x = 0;
      if (robots[j].y < 0) robots[j].y = 99;
      if (robots[j].y > 99) robots[j].y = 0;
    }

    // Print robot positions
    for (int j = 0; j < MAX_ROBOTS; j++) {
      printf("Robot %d: (%d, %d, %d)\n", j, robots[j].x, robots[j].y, robots[j].dir);
    }
    printf("\n");
  }

  return 0;
}