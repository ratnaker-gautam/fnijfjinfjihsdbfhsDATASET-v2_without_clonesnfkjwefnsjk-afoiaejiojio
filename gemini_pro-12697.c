//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_TOWERS 3
#define MAX_DISKS 10

typedef struct {
  int num_disks;
  int disks[MAX_DISKS];
} tower;

void print_towers(tower towers[MAX_TOWERS]) {
  for (int i = 0; i < MAX_TOWERS; i++) {
    printf("Tower %d: ", i + 1);
    for (int j = 0; j < towers[i].num_disks; j++) {
      printf("%d ", towers[i].disks[j]);
    }
    printf("\n");
  }
}

int main() {
  tower towers[MAX_TOWERS];

  // Initialize towers
  for (int i = 0; i < MAX_TOWERS; i++) {
    towers[i].num_disks = 0;
  }

  // Get number of disks
  int num_disks;
  printf("Enter the number of disks: ");
  scanf("%d", &num_disks);

  // Initialize first tower
  for (int i = 0; i < num_disks; i++) {
    towers[0].disks[i] = num_disks - i;
    towers[0].num_disks++;
  }

  // Solve Tower of Hanoi
  hanoi(towers, 0, 1, 2, num_disks);

  // Print result
  print_towers(towers);

  return 0;
}

void hanoi(tower towers[MAX_TOWERS], int src, int dst, int aux, int num_disks) {
  if (num_disks == 1) {
    // Move disk from source to destination
    towers[dst].disks[towers[dst].num_disks++] = towers[src].disks[--towers[src].num_disks];
  } else {
    // Move top n-1 disks from source to auxiliary
    hanoi(towers, src, aux, dst, num_disks - 1);

    // Move bottom disk from source to destination
    towers[dst].disks[towers[dst].num_disks++] = towers[src].disks[--towers[src].num_disks];

    // Move top n-1 disks from auxiliary to destination
    hanoi(towers, aux, dst, src, num_disks - 1);
  }
}