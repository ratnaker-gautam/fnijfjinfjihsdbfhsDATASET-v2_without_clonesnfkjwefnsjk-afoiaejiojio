//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: post-apocalyptic
// The year is 20XX. The world has been ravaged by nuclear war.
// You are a lone survivor, wandering the wasteland in search of food and supplies.
// One day, you come across a strange sight: three metal rods, each with a number of discs stacked on them.
// You know that this is the legendary Tower of Hanoi puzzle.
// You decide to try to solve it, hoping that it will help you pass the time and forget the horrors of the outside world.

#include <stdio.h>
#include <stdlib.h>

// The main function.
int main() {
  // The number of discs.
  int n;

  // Get the number of discs from the user.
  printf("Enter the number of discs: ");
  scanf("%d", &n);

  // Check if the number of discs is valid.
  if (n <= 0) {
    printf("Invalid number of discs.\n");
    return 1;
  }

  // Create the three rods.
  int rods[3][n];

  // Initialize the rods.
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < n; j++) {
      rods[i][j] = 0;
    }
  }

  // Place the discs on the first rod.
  for (int i = 0; i < n; i++) {
    rods[0][i] = n - i;
  }

  // Solve the Tower of Hanoi puzzle.
  tower_of_hanoi(n, rods, 0, 1, 2);

  // Print the solution.
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < n; j++) {
      printf("%d ", rods[i][j]);
    }
    printf("\n");
  }

  return 0;
}

// The function to solve the Tower of Hanoi puzzle.
void tower_of_hanoi(int n, int rods[3][n], int from, int to, int aux) {
  // If there is only one disc, move it from the from rod to the to rod.
  if (n == 1) {
    rods[to][0] = rods[from][0];
    rods[from][0] = 0;
    return;
  }

  // Move the top n-1 discs from the from rod to the aux rod.
  tower_of_hanoi(n-1, rods, from, aux, to);

  // Move the nth disc from the from rod to the to rod.
  rods[to][0] = rods[from][0];
  rods[from][0] = 0;

  // Move the n-1 discs from the aux rod to the to rod.
  tower_of_hanoi(n-1, rods, aux, to, from);
}