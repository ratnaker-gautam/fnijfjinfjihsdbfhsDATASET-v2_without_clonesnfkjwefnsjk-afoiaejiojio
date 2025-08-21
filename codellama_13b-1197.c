//Code Llama-13B DATASET v1.0 Category: Game ; Style: happy
/*
 * Happy C Game
 *
 * This is a simple C program that generates a random number and checks if it's
 * a happy number or not. Happy numbers are numbers that are equal to the sum
 * of their digits, squared, and the process is repeated until the number
 * becomes 1 or a cycle is detected.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to check if a number is a happy number
int is_happy(int num) {
  int sum = 0;
  while (num != 1) {
    sum = 0;
    while (num > 0) {
      sum += (num % 10) * (num % 10);
      num /= 10;
    }
    num = sum;
    if (sum == 1) {
      return 1;
    }
  }
  return 0;
}

// Function to generate a random number
int random_num() {
  int num = 0;
  while (num < 100 || num > 999) {
    num = rand() % 1000;
  }
  return num;
}

// Main function
int main() {
  // Generate a random number
  int num = random_num();

  // Check if the number is a happy number
  int happy = is_happy(num);

  // Print the result
  if (happy) {
    printf("The number %d is a happy number.\n", num);
  } else {
    printf("The number %d is not a happy number.\n", num);
  }

  return 0;
}