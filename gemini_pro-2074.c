//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: romantic
#include <stdio.h>

// A recursive function to calculate the number of ways to climb n stairs,
// where you can take either 1 or 2 steps at a time.
int climbStairs(int n) {
  // If the number of stairs is 0 or 1, there is only one way to climb it.
  if (n == 0 || n == 1) {
    return 1;
  }

  // The number of ways to climb n stairs is the sum of the number of ways to climb
  // n-1 stairs and the number of ways to climb n-2 stairs.
  return climbStairs(n - 1) + climbStairs(n - 2);
}

// A recursive function to print all the possible ways to climb n stairs,
// where you can take either 1 or 2 steps at a time.
void printAllWaysToClimbStairs(int n) {
  // If the number of stairs is 0, there is only one way to climb it: do nothing.
  if (n == 0) {
    printf("Do nothing.\n");
    return;
  }

  // If the number of stairs is 1, there is only one way to climb it: take 1 step.
  if (n == 1) {
    printf("Take 1 step.\n");
    return;
  }

  // If the number of stairs is greater than 1, there are two ways to climb it:
  // 1) Take 1 step and then climb the remaining n-1 stairs.
  // 2) Take 2 steps and then climb the remaining n-2 stairs.
  printf("Take 1 step and then climb the remaining %d stairs:\n", n - 1);
  printAllWaysToClimbStairs(n - 1);
  printf("Take 2 steps and then climb the remaining %d stairs:\n", n - 2);
  printAllWaysToClimbStairs(n - 2);
}

int main() {
  // The number of stairs to climb.
  int n = 4;

  // The number of ways to climb n stairs.
  int numWays = climbStairs(n);

  // Print the number of ways to climb n stairs.
  printf("The number of ways to climb %d stairs is %d.\n", n, numWays);

  // Print all the possible ways to climb n stairs.
  printf("The possible ways to climb %d stairs are:\n", n);
  printAllWaysToClimbStairs(n);

  return 0;
}