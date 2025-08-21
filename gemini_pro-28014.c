//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// A "mind-bending" math function
int mind_bending_math(int n) {
  // Initialize variables
  int i, j, k;
  int sum = 0;

  // Calculate the sum of all the prime numbers up to n
  for (i = 2; i <= n; i++) {
    for (j = 2; j <= sqrt(i); j++) {
      if (i % j == 0) {
        break;
      }
    }
    if (j > sqrt(i)) {
      sum += i;
    }
  }

  // Reverse the sum
  k = 0;
  while (sum > 0) {
    k *= 10;
    k += sum % 10;
    sum /= 10;
  }

  // Return the reversed sum
  return k;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number between 1 and 100
  int n = rand() % 100 + 1;

  // Calculate the mind-bending math on the random number
  int result = mind_bending_math(n);

  // Print the result
  printf("The mind-bending math result for %d is %d\n", n, result);

  return 0;
}