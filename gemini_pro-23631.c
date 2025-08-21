//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_int(int min, int max) {
  return min + rand() % (max - min + 1);
}

// Function to check if a number is prime
int is_prime(int n) {
  if (n <= 1) {
    return 0;
  }
  for (int i = 2; i <= n / 2; ++i) {
    if (n % i == 0) {
      return 0;
    }
  }
  return 1;
}

// Function to find the sum of the first n prime numbers
int sum_of_first_n_primes(int n) {
  int sum = 0;
  int count = 0;
  int i = 2;

  while (count < n) {
    if (is_prime(i)) {
      sum += i;
      count++;
    }
    i++;
  }

  return sum;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number between 1 and 100
  int n = rand_int(1, 100);

  // Find the sum of the first n prime numbers
  int sum = sum_of_first_n_primes(n);

  // Print the result
  printf("The sum of the first %d prime numbers is %d\n", n, sum);

  return 0;
}