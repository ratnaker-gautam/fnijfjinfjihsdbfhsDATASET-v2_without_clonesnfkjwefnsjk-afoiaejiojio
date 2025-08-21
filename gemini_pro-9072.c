//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: dynamic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the tower structure
typedef struct Tower {
  int size;
  int *disks;
} Tower;

// Create a new tower with the given size
Tower *createTower(int size) {
  Tower *tower = malloc(sizeof(Tower));
  tower->size = size;
  tower->disks = malloc(sizeof(int) * size);
  for (int i = 0; i < size; i++) {
    tower->disks[i] = size - i;
  }
  return tower;
}

// Free the memory allocated for the tower
void freeTower(Tower *tower) {
  free(tower->disks);
  free(tower);
}

// Move a disk from one tower to another
void moveDisk(Tower *from, Tower *to) {
  int disk = from->disks[from->size - 1];
  from->size--;
  to->disks[to->size++] = disk;
}

// Solve the Tower of Hanoi problem with the given number of disks
void solveTowerOfHanoi(int numDisks) {
  // Create the three towers
  Tower *tower1 = createTower(numDisks);
  Tower *tower2 = createTower(numDisks);
  Tower *tower3 = createTower(numDisks);

  // Solve the problem
  solveTowerOfHanoiHelper(numDisks, tower1, tower2, tower3);

  // Free the memory allocated for the towers
  freeTower(tower1);
  freeTower(tower2);
  freeTower(tower3);
}

// Solve the Tower of Hanoi problem with the given number of disks and towers
void solveTowerOfHanoiHelper(int numDisks, Tower *from, Tower *to, Tower *aux) {
  if (numDisks == 1) {
    moveDisk(from, to);
    return;
  }

  // Move the top n-1 disks from the from tower to the aux tower
  solveTowerOfHanoiHelper(numDisks - 1, from, aux, to);

  // Move the nth disk from the from tower to the to tower
  moveDisk(from, to);

  // Move the top n-1 disks from the aux tower to the to tower
  solveTowerOfHanoiHelper(numDisks - 1, aux, to, from);
}

// Print the towers
void printTowers(Tower *tower1, Tower *tower2, Tower *tower3) {
  printf("Tower 1: ");
  for (int i = 0; i < tower1->size; i++) {
    printf("%d ", tower1->disks[i]);
  }
  printf("\n");

  printf("Tower 2: ");
  for (int i = 0; i < tower2->size; i++) {
    printf("%d ", tower2->disks[i]);
  }
  printf("\n");

  printf("Tower 3: ");
  for (int i = 0; i < tower3->size; i++) {
    printf("%d ", tower3->disks[i]);
  }
  printf("\n");
}

// Main function
int main() {
  // Solve the Tower of Hanoi problem with the given number of disks
  solveTowerOfHanoi(3);

  return 0;
}