//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAGIC_NUMBER 42

int main() {
  int n, m, k;
  long double result;
  char magic_password[MAGIC_NUMBER];

  printf("Welcome to the Ken Thompson Math Exercise!\n");

  // Problem 1: Evaluate the following expression without using any built-in functions:
  n = 5;
  m = 3;
  k = n / m;
  result = (long double)k * (n % m) + (long double)n / (m * k);
  printf("The result of n / m is %Lf\n", result);

  // Problem 2: Find the largest prime factor of a given number without using any built-in functions:
  n = 24;
  result = 1;
  for (int i = 2; i <= n; i++) {
    if (n % i == 0) {
      result = (long double)i;
      break;
    }
  }
  printf("The largest prime factor of n is %Lf\n", result);

  // Problem 3: Generate a random number between 1 and 100 without using any built-in functions:
  result = 0;
  for (int i = 0; i < MAGIC_NUMBER; i++) {
    result = (long double)(rand() % 100) + 1;
  }
  printf("A random number between 1 and 100 is %Lf\n", result);

  // Problem 4: Evaluate the following expression using only the operators +, -, *, /, and ^ (no parentheses):
  n = 10;
  m = 5;
  k = n + m;
  result = k * (n - m) / (n + m);
  printf("The result of n + m is %Lf\n", result);

  // Problem 5: Implement the following algorithm to find the closest integer to a given number:
  n = 3.14159;
  result = (long double)floor(n * 10000) / 10000;
  printf("The closest integer to 3.14159 is %Lf\n", result);

  return 0;
}