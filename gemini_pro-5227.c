//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: Donald Knuth
// Behold, a valiant robotic squire, crafted in the Digital Scriptorium of Donald Knuth.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the compass points, for the robot's directional guidance.
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Initialize the robot's state, like a newborn automaton.
int x = 0, y = 0, facing = NORTH;

// Array of integers, a novel data structure for storing random distances.
int distances[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

// A function that generates a random number within a specified range, using the Knuthian method.
int random_range(int min, int max) {
  return min + rand() % (max - min + 1);
}

// A procedure that moves the robot forward, one step at a time.
void move() {
  switch (facing) {
    case NORTH: y++; break;
    case EAST: x++; break;
    case SOUTH: y--; break;
    case WEST: x--; break;
  }
}

// A procedure that rotates the robot, with equal probability, either clockwise or counterclockwise.
void rotate() {
  facing = random_range(0, 3);
}

// The main function, a nexus of robotic control and algorithmic whimsy.
int main() {
  // Initialize the random number generator, a source of uncertainty for our robotic wanderer.
  srand(time(0));

  // A loop that simulates the robot's tireless exploration, until the battery runs low or the floor is covered in pixels.
  while (1) {
    // A random choice, a reflection of the robot's autonomous nature.
    int choice = random_range(0, 1);

    if (choice) {
      // Move forward, with purpose and determination.
      move();
    } else {
      // Rotate, exploring new directions with curiosity.
      rotate();
    }

    // Print the robot's current position, a testament to its journey.
    printf("(%d, %d) facing %d\n", x, y, facing);
  }

  return 0;
}