//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of prime numbers to generate
#define MAX_PRIMES 1000000

// Create an array to store the prime numbers
int primes[MAX_PRIMES];

// Function to check if a number is prime
int is_prime(int n) {
  if (n <= 1) {
    return 0;
  }
  for (int i = 2; i <= sqrt(n); i++) {
    if (n % i == 0) {
      return 0;
    }
  }
  return 1;
}

// Function to generate the prime numbers
void generate_primes() {
  int count = 0;
  int number = 2;
  while (count < MAX_PRIMES) {
    if (is_prime(number)) {
      primes[count] = number;
      count++;
    }
    number++;
  }
}

// Function to print the prime numbers
void print_primes() {
  for (int i = 0; i < MAX_PRIMES; i++) {
    printf("%d ", primes[i]);
  }
  printf("\n");
}

// Main function
int main() {
  // Generate the prime numbers
  generate_primes();

  // Print the prime numbers
  print_primes();

  return 0;
}