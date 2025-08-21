//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare the function to generate a random number
int generate_random_number(int min, int max) {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number between min and max
  return rand() % (max - min + 1) + min;
}

// Declare the function to check if a number is prime
int is_prime(int number) {
  // If the number is less than 2, it is not prime
  if (number < 2) {
    return 0;
  }

  // If the number is 2, it is prime
  if (number == 2) {
    return 1;
  }

  // If the number is divisible by 2, it is not prime
  if (number % 2 == 0) {
    return 0;
  }

  // Check if the number is divisible by any number between 3 and the square root of the number
  for (int i = 3; i <= number / 2; i+=2) {
    if (number % i == 0) {
      return 0;
    }
  }

  // If the number is divisible by no number between 2 and the square root of the number, it is prime
  return 1;
}

// Declare the function to generate a prime number
int generate_prime_number() {
  // Generate a random number between 1 and 1000
  int number = generate_random_number(1, 1000);

  // Check if the number is prime
  while (!is_prime(number)) {
    // Generate a new random number between 1 and 1000
    number = generate_random_number(1, 1000);
  }

  // Return the prime number
  return number;
}

// Declare the main function
int main() {
  // Generate a random prime number
  int prime_number = generate_prime_number();

  // Print the prime number
  printf("The prime number is: %d\n", prime_number);

  return 0;
}