//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Donald Knuth
// Donald Knuth's Tower of Hanoi Program

#include <stdio.h>

int main() {
  int nDisks = 4; // number of disks
  int src = 1, dest = 2, temp = 3; // source, destination, and temp towers

  printf("Tower of Hanoi Problem\n");
  printf("Number of disks: %d\n", nDisks);
  printf("Source tower: %d\n", src);
  printf("Destination tower: %d\n", dest);
  printf("Temporary tower: %d\n\n", temp);

  // print initial state
  printf("Initial state:\n");
  printTower(src, nDisks);
  printTower(dest, 0);
  printTower(temp, 0);

  // solve the problem
  solve(nDisks, src, dest, temp);

  // print final state
  printf("\nFinal state:\n");
  printTower(src, 0);
  printTower(dest, nDisks);
  printTower(temp, 0);

  return 0;
}

// print a tower
void printTower(int tower, int nDisks) {
  printf("%d: ", tower);
  for (int i = nDisks; i > 0; i--) {
    printf(" %d", i);
  }
  printf("\n");
}

// solve the problem
void solve(int nDisks, int src, int dest, int temp) {
  if (nDisks == 1) {
    moveDisk(src, dest);
  } else {
    solve(nDisks - 1, src, temp, dest);
    solve(1, src, dest, temp);
    solve(nDisks - 1, temp, dest, src);
  }
}

// move a disk from one tower to another
void moveDisk(int src, int dest) {
  printf("Move disk from %d to %d\n", src, dest);
}