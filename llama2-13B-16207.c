//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PI 3.14159

void math_exercise(int num_exercises) {
  int i, j, k;
  double sum, product, average;
  char grade;

  // Exercise 1: Evaluate the expression 2 + 2 * 3 + 4 - 5
  sum = 2 + 2 * 3 + 4 - 5;
  printf("Exercise 1: %f\n", sum);

  // Exercise 2: Simplify the expression (2 + 3) * 4 - 5
  product = (2 + 3) * 4 - 5;
  printf("Exercise 2: %f\n", product);

  // Exercise 3: Evaluate the expression (2 * 3) + 4 / 5
  sum = (2 * 3) + 4 / 5;
  printf("Exercise 3: %f\n", sum);

  // Exercise 4: Simplify the expression 2 + 3 * 4 / 5
  product = 2 + 3 * 4 / 5;
  printf("Exercise 4: %f\n", product);

  // Exercise 5: Evaluate the expression PI * (2 + 3) / 4
  sum = PI * (2 + 3) / 4;
  printf("Exercise 5: %f\n", sum);

  // Exercise 6: Simplify the expression (2 * 3) * 4 - 5
  product = (2 * 3) * 4 - 5;
  printf("Exercise 6: %f\n", product);

  // Exercise 7: Evaluate the expression 2 + 3 * 4 * 5 / 6
  sum = 2 + 3 * 4 * 5 / 6;
  printf("Exercise 7: %f\n", sum);

  // Exercise 8: Simplify the expression (2 + 3) * 4 * 5 / 6
  product = (2 + 3) * 4 * 5 / 6;
  printf("Exercise 8: %f\n", product);

  // Exercise 9: Evaluate the expression 2 * 3 * 4 * 5 / 6 - 1
  sum = 2 * 3 * 4 * 5 / 6 - 1;
  printf("Exercise 9: %f\n", sum);

  // Exercise 10: Simplify the expression (2 * 3) * 4 * 5 / 6 - 1
  product = (2 * 3) * 4 * 5 / 6 - 1;
  printf("Exercise 10: %f\n", product);

  // Evaluate the average of the exercises
  average = (sum + product) / 2;
  printf("Average: %f\n", average);

  // Print the final grade
  grade = (average > 8) ? 'A' : (average > 6) ? 'B' : 'C';
  printf("Grade: %c\n", grade);
}

int main() {
  math_exercise(10);
  return 0;
}