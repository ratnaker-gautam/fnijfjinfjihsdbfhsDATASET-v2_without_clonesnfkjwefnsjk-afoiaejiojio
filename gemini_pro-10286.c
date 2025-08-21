//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: artistic
#include <stdio.h>

// Function to print the current state of the towers.
void print_towers(int num_disks, int tower1[], int tower2[], int tower3[]) {
  // Print the first tower.
  printf("Tower 1: ");
  for (int i = 0; i < num_disks; i++) {
    printf("%d ", tower1[i]);
  }
  printf("\n");

  // Print the second tower.
  printf("Tower 2: ");
  for (int i = 0; i < num_disks; i++) {
    printf("%d ", tower2[i]);
  }
  printf("\n");

  // Print the third tower.
  printf("Tower 3: ");
  for (int i = 0; i < num_disks; i++) {
    printf("%d ", tower3[i]);
  }
  printf("\n\n");
}

// Function to move a disk from one tower to another.
void move_disk(int disk, int from_tower[], int to_tower[]) {
  // Remove the disk from the from_tower.
  int from_index = -1;
  for (int i = 0; i < 3; i++) {
    if (from_tower[i] == disk) {
      from_index = i;
      break;
    }
  }
  from_tower[from_index] = 0;

  // Add the disk to the to_tower.
  int to_index = -1;
  for (int i = 0; i < 3; i++) {
    if (to_tower[i] == 0) {
      to_index = i;
      break;
    }
  }
  to_tower[to_index] = disk;
}

// Function to solve the Tower of Hanoi problem.
void tower_of_hanoi(int num_disks, int tower1[], int tower2[], int tower3[]) {
  // Base case: If there is only one disk, move it from the first tower to the third tower.
  if (num_disks == 1) {
    move_disk(1, tower1, tower3);
    return;
  }

  // Recursive case: Move the top n-1 disks from the first tower to the second tower.
  tower_of_hanoi(num_disks - 1, tower1, tower3, tower2);

  // Move the nth disk from the first tower to the third tower.
  move_disk(num_disks, tower1, tower3);

  // Recursive case: Move the top n-1 disks from the second tower to the third tower.
  tower_of_hanoi(num_disks - 1, tower2, tower1, tower3);
}

int main() {
  // Initialize the towers.
  int num_disks = 3;
  int tower1[] = {3, 2, 1};
  int tower2[] = {0, 0, 0};
  int tower3[] = {0, 0, 0};

  // Solve the Tower of Hanoi problem.
  tower_of_hanoi(num_disks, tower1, tower2, tower3);

  // Print the final state of the towers.
  print_towers(num_disks, tower1, tower2, tower3);

  return 0;
}