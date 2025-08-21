//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
  int num1, num2, sum = 0;
  char op;

  // Game of Life
  srand(time(NULL));
  for (int i = 0; i < 100; i++) {
    num1 = rand() % 10 + 1;
    num2 = rand() % 10 + 1;
    op = (num1 + num2) % 2 == 0 ? '+' : '-';
    sum = num1 + num2 + op;
    printf("Generation %d: %d%c%d = %d\n", i, num1, op, num2, sum);
  }

  // Fibonacci
  int fib = 0, previous = 0;
  for (int i = 0; i < 10; i++) {
    fib = previous + (previous > 0 ? fib : 0);
    previous = fib;
    sum = fib;
    printf("Fibonacci %d: %d\n", i, fib);
  }

  // Palindrome
  char str[10];
  for (int i = 0; i < 10; i++) {
    str[i] = 'a' + (rand() % 26);
  }
  int j = 0;
  for (int i = 0; i < 10; i++) {
    if (str[i] == str[j]) {
      j++;
    }
  }
  sum = j;
  printf("Palindrome: %s (%d)\n", str, j);

  // Magic
  int magic = 0;
  for (int i = 0; i < 10; i++) {
    magic = (magic * MAGIC_NUMBER) % MAGIC_NUMBER;
    sum = magic;
    printf("Magic %d: %d\n", i, magic);
  }

  return 0;
}