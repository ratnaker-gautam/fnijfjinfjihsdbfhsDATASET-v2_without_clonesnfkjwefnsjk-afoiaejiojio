//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: portable
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of disks
#define MAX_DISKS 10

// Define the number of towers
#define NUM_TOWERS 3

// Define the tower names
#define TOWER_A "A"
#define TOWER_B "B"
#define TOWER_C "C"

// Define the disk names
#define DISK_1 "1"
#define DISK_2 "2"
#define DISK_3 "3"
#define DISK_4 "4"
#define DISK_5 "5"
#define DISK_6 "6"
#define DISK_7 "7"
#define DISK_8 "8"
#define DISK_9 "9"
#define DISK_10 "10"

// Define the move function
void move(char from, char to) {
  printf("Move disk from %c to %c\n", from, to);
}

// Define the solve function
void solve(int num_disks, char from, char to, char via) {
  // If there is only one disk, move it directly
  if (num_disks == 1) {
    move(from, to);
    return;
  }

  // Move the top n-1 disks from the from tower to the via tower
  solve(num_disks - 1, from, via, to);

  // Move the remaining disk from the from tower to the to tower
  move(from, to);

  // Move the n-1 disks from the via tower to the to tower
  solve(num_disks - 1, via, to, from);
}

// Define the main function
int main() {
  // Solve the Tower of Hanoi problem with 10 disks
  solve(10, TOWER_A, TOWER_C, TOWER_B);

  return 0;
}