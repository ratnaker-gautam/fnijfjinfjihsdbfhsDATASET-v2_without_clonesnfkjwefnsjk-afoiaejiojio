//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to generate a random number between 1 and 100
int generateRandomNumber() {
  return rand() % 100 + 1;
}

// Function to check if a number is prime
int isPrime(int number) {
  if (number <= 1) {
    return 0;
  }

  for (int i = 2; i <= sqrt(number); i++) {
    if (number % i == 0) {
      return 0;
    }
  }

  return 1;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate 100 random numbers
  int numbers[100];
  for (int i = 0; i < 100; i++) {
    numbers[i] = generateRandomNumber();
  }

  // Print the numbers
  printf("Generated numbers:\n");
  for (int i = 0; i < 100; i++) {
    printf("%d ", numbers[i]);
  }
  printf("\n");

  // Count the number of prime numbers
  int primeCount = 0;
  for (int i = 0; i < 100; i++) {
    if (isPrime(numbers[i])) {
      primeCount++;
    }
  }

  // Print the number of prime numbers
  printf("Number of prime numbers: %d\n", primeCount);

  return 0;
}