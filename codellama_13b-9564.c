//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: real-life
// Tower of Hanoi Problem in a real-life style
#include <stdio.h>

int main() {
  int n = 3; // number of disks
  int from_rod = 1; // initial rod
  int to_rod = 2; // target rod
  int aux_rod = 3; // auxiliary rod

  // print the initial state of the towers
  printf("Initial state:\n");
  printf("Rod 1: ");
  for (int i = n; i > 0; i--) {
    printf("%d ", i);
  }
  printf("\n");
  printf("Rod 2: ");
  for (int i = 0; i < n; i++) {
    printf(" ");
  }
  printf("\n");
  printf("Rod 3: ");
  for (int i = 0; i < n; i++) {
    printf(" ");
  }
  printf("\n");

  // move the disks from the initial rod to the target rod
  while (n > 0) {
    // move the top disk from the initial rod to the target rod
    printf("Move the top disk from rod %d to rod %d\n", from_rod, to_rod);
    n--;

    // move the remaining disks from the initial rod to the auxiliary rod
    printf("Move the remaining disks from rod %d to rod %d\n", from_rod, aux_rod);
    n--;

    // move the remaining disks from the auxiliary rod to the target rod
    printf("Move the remaining disks from rod %d to rod %d\n", aux_rod, to_rod);
    n--;
  }

  // print the final state of the towers
  printf("Final state:\n");
  printf("Rod 1: ");
  for (int i = 0; i < n; i++) {
    printf(" ");
  }
  printf("\n");
  printf("Rod 2: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", i);
  }
  printf("\n");
  printf("Rod 3: ");
  for (int i = 0; i < n; i++) {
    printf(" ");
  }
  printf("\n");

  return 0;
}