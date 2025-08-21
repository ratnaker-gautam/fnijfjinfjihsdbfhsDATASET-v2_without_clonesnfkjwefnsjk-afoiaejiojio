//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: post-apocalyptic
#include <stdio.h>

// The Rusty Tower of Hanoi Puzzle
int main() {
  // Gather the rusty rods
  int num_rods = 3;
  int rods[num_rods];
  for (int i = 0; i < num_rods; i++) rods[i] = 0;

  // Gather the rusted disks
  int num_disks = 5;
  int disks[num_disks];
  for (int i = 0; i < num_disks; i++) disks[i] = 0;

  // Place the rusted disks on the first rod
  for (int i = 0; i < num_disks; i++) {
    rods[0] |= (1 << i);
  }

  // The wasteland wanderer begins their journey
  int moves = 0;
  int from_rod, to_rod;
  while (rods[2] != (1 << (num_disks - 1))) {
    // Find the highest disk on the first two rods
    int highest_on_rod1 = -1;
    for (int i = 0; i < num_disks; i++) {
      if ((rods[0] & (1 << i)) != 0) {
        highest_on_rod1 = i;
        break;
      }
    }
    int highest_on_rod2 = -1;
    for (int i = 0; i < num_disks; i++) {
      if ((rods[1] & (1 << i)) != 0) {
        highest_on_rod2 = i;
        break;
      }
    }

    // Determine which rod to move the highest disk from and to
    if (highest_on_rod1 == -1) {
      from_rod = 1;
      to_rod = 0;
    } else if (highest_on_rod2 == -1) {
      from_rod = 0;
      to_rod = 1;
    } else if (highest_on_rod1 < highest_on_rod2) {
      from_rod = 0;
      to_rod = 2;
    } else {
      from_rod = 1;
      to_rod = 2;
    }

    // Move the highest disk
    rods[from_rod] ^= (1 << highest_on_rod1);
    rods[to_rod] |= (1 << highest_on_rod1);

    // Count the move
    moves++;
  }

  // The wasteland wanderer has completed their journey
  printf("The Tower of Hanoi has been solved in %d moves.\n", moves);

  return 0;
}