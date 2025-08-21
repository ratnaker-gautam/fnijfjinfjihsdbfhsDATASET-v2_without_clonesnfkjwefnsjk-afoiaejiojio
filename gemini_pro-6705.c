//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to check if a number is prime
int isPrime(int n) {
  if (n <= 1) {
    return 0;
  }
  for (int i = 2; i <= n / 2; i++) {
    if (n % i == 0) {
      return 0;
    }
  }
  return 1;
}

// Function to generate a random number between two numbers
int randomNumber(int min, int max) {
  return (rand() % (max - min + 1)) + min;
}

int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Romeo's list of prime numbers
  int romeo[100];
  int romeoCount = 0;

  // Juliet's list of prime numbers
  int juliet[100];
  int julietCount = 0;

  // Romeo's turn
  for (int i = 0; i < 100; i++) {
    int number = randomNumber(1, 1000);
    if (isPrime(number)) {
      romeo[romeoCount] = number;
      romeoCount++;
    }
  }

  // Juliet's turn
  for (int i = 0; i < 100; i++) {
    int number = randomNumber(1, 1000);
    if (isPrime(number)) {
      juliet[julietCount] = number;
      julietCount++;
    }
  }

  // Compare Romeo's and Juliet's lists
  int matches = 0;
  for (int i = 0; i < romeoCount; i++) {
    for (int j = 0; j < julietCount; j++) {
      if (romeo[i] == juliet[j]) {
        matches++;
      }
    }
  }

  // Print the results
  printf("Romeo's list of prime numbers:\n");
  for (int i = 0; i < romeoCount; i++) {
    printf("%d ", romeo[i]);
  }
  printf("\n\n");

  printf("Juliet's list of prime numbers:\n");
  for (int i = 0; i < julietCount; i++) {
    printf("%d ", juliet[i]);
  }
  printf("\n\n");

  printf("The number of matching prime numbers: %d\n", matches);

  return 0;
}