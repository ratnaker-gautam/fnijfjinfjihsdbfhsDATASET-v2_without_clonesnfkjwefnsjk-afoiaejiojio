//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: active
#include <stdio.h>
#include <stdlib.h>

// Define the number of disks
#define NUM_DISKS 3

// Define the towers
#define TOWER_A 1
#define TOWER_B 2
#define TOWER_C 3

// Define the colors
#define COLOR_RED 1
#define COLOR_GREEN 2
#define COLOR_BLUE 3

// Define the print colors
#define PRINT_COLOR_RED "\x1b[31m"
#define PRINT_COLOR_GREEN "\x1b[32m"
#define PRINT_COLOR_BLUE "\x1b[34m"
#define PRINT_COLOR_RESET "\x1b[0m"

// Print a disk
void printDisk(int disk, int color) {
  switch (color) {
    case COLOR_RED:
      printf(PRINT_COLOR_RED);
      break;
    case COLOR_GREEN:
      printf(PRINT_COLOR_GREEN);
      break;
    case COLOR_BLUE:
      printf(PRINT_COLOR_BLUE);
      break;
  }
  printf(" Disk %d ", disk);
  printf(PRINT_COLOR_RESET);
}

// Move a disk from one tower to another
void moveDisk(int disk, int fromTower, int toTower) {
  printf("Move disk %d from tower %d to tower %d\n", disk, fromTower, toTower);
}

// Solve the Tower of Hanoi problem
void towerOfHanoi(int numDisks, int fromTower, int toTower, int auxTower) {
  // Base case: no disks to move
  if (numDisks == 0) {
    return;
  }

  // Move the top n-1 disks from the from tower to the aux tower
  towerOfHanoi(numDisks - 1, fromTower, auxTower, toTower);

  // Move the nth disk from the from tower to the to tower
  moveDisk(numDisks, fromTower, toTower);

  // Move the n-1 disks from the aux tower to the to tower
  towerOfHanoi(numDisks - 1, auxTower, toTower, fromTower);
}

// Main function
int main() {
  // Solve the Tower of Hanoi problem
  towerOfHanoi(NUM_DISKS, TOWER_A, TOWER_C, TOWER_B);

  return 0;
}