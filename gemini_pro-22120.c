//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int random_range(int min, int max) {
  return rand() % (max - min + 1) + min;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Declare the variables
  int num1, num2, result;

  // Generate two random numbers between 1 and 100
  num1 = random_range(1, 100);
  num2 = random_range(1, 100);

  // Perform the addition operation
  result = num1 + num2;

  // Print the result
  printf("The sum of %d and %d is %d\n", num1, num2, result);

  // Generate two random numbers between 1 and 100
  num1 = random_range(1, 100);
  num2 = random_range(1, 100);

  // Perform the subtraction operation
  result = num1 - num2;

  // Print the result
  printf("The difference of %d and %d is %d\n", num1, num2, result);

  // Generate two random numbers between 1 and 100
  num1 = random_range(1, 100);
  num2 = random_range(1, 100);

  // Perform the multiplication operation
  result = num1 * num2;

  // Print the result
  printf("The product of %d and %d is %d\n", num1, num2, result);

  // Generate two random numbers between 1 and 100
  num1 = random_range(1, 100);
  num2 = random_range(1, 100);

  // Perform the division operation
  result = num1 / num2;

  // Print the result
  printf("The quotient of %d and %d is %d\n", num1, num2, result);

  // Generate two random numbers between 1 and 100
  num1 = random_range(1, 100);
  num2 = random_range(1, 100);

  // Perform the modulus operation
  result = num1 % num2;

  // Print the result
  printf("The remainder of %d divided by %d is %d\n", num1, num2, result);

  return 0;
}