//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: automated
/*
 * Tower of Hanoi Problem
 *
 * Program in automated style
 */

#include <stdio.h>

int main() {
  int n = 4; // Number of disks
  char from = 'A'; // Start tower
  char temp = 'B'; // Temporary tower
  char to = 'C'; // Target tower
  int i, j;

  // Print the initial state of the towers
  printf("Initial state:\n");
  for (i = n; i >= 1; i--) {
    printf(" %c ", from + i - 1);
  }
  printf("\n");
  for (i = n; i >= 1; i--) {
    printf(" %c ", temp + i - 1);
  }
  printf("\n");
  for (i = n; i >= 1; i--) {
    printf(" %c ", to + i - 1);
  }
  printf("\n");

  // Solve the Tower of Hanoi problem
  while (n > 0) {
    // Move the top disk from the start tower to the temporary tower
    printf("Move disk %d from %c to %c\n", n, from, temp);
    // Move the top disk from the temporary tower to the target tower
    printf("Move disk %d from %c to %c\n", n, temp, to);
    // Move the top disk from the start tower to the target tower
    printf("Move disk %d from %c to %c\n", n, from, to);
    n--;
  }

  // Print the final state of the towers
  printf("Final state:\n");
  for (i = n; i >= 1; i--) {
    printf(" %c ", from + i - 1);
  }
  printf("\n");
  for (i = n; i >= 1; i--) {
    printf(" %c ", temp + i - 1);
  }
  printf("\n");
  for (i = n; i >= 1; i--) {
    printf(" %c ", to + i - 1);
  }
  printf("\n");

  return 0;
}