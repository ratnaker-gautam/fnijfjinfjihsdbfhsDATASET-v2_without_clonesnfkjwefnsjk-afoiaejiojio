//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: surrealist
// Surrealist Tower of Hanoi

#include <stdio.h>

int main() {
  int n;
  printf("Enter the number of disks: ");
  scanf("%d", &n);

  // Initialize the disks
  int disks[n];
  for (int i = 0; i < n; i++) {
    disks[i] = i;
  }

  // Print the initial state
  printf("Initial state:\n");
  printDisks(disks, n);

  // Solve the Tower of Hanoi
  towerOfHanoi(disks, n, 0, 1, 2);

  // Print the final state
  printf("Final state:\n");
  printDisks(disks, n);

  return 0;
}

void printDisks(int disks[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", disks[i]);
  }
  printf("\n");
}

void towerOfHanoi(int disks[], int n, int from, int to, int via) {
  if (n == 1) {
    moveDisk(disks, from, to);
  } else {
    towerOfHanoi(disks, n - 1, from, via, to);
    towerOfHanoi(disks, 1, from, to, via);
    towerOfHanoi(disks, n - 1, via, to, from);
  }
}

void moveDisk(int disks[], int from, int to) {
  int disk = disks[from];
  disks[from] = 0;
  disks[to] = disk;
}