//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAGIC_NUMBER 42

// Define a function to calculate the Fibonacci sequence
int fibonacci(int n) {
  if (n == 0) {
    return 0;
  } else if (n == 1) {
    return 1;
  } else {
    return fibonacci(n-1) + fibonacci(n-2);
  }
}

// Define a function to generate a random number between 1 and 100
int random_number(void) {
  return rand() % 100 + 1;
}

// Define a function to check if a number is prime
int is_prime(int n) {
  if (n == 1) {
    return 0;
  } else if (n % 2 == 0) {
    return 1;
  } else {
    for (int i = 3; i * i <= n; i += 2) {
      if (n % i == 0) {
        return 0;
      }
    }
    return 1;
  }
}

int main() {
  srand(time(NULL));

  // Generate 10 random numbers between 1 and 100
  int numbers[10];
  for (int i = 0; i < 10; i++) {
    numbers[i] = random_number();
  }

  // Calculate the Fibonacci sequence for each number
  int fibonacci_sequences[10];
  for (int i = 0; i < 10; i++) {
    fibonacci_sequences[i] = fibonacci(numbers[i]);
  }

  // Check if each number is prime
  int primes[10];
  for (int i = 0; i < 10; i++) {
    primes[i] = is_prime(numbers[i]);
  }

  // Print the results
  for (int i = 0; i < 10; i++) {
    printf("%d: %d\n", i, fibonacci_sequences[i]);
    printf("%d: %d\n", i, primes[i]);
  }

  return 0;
}