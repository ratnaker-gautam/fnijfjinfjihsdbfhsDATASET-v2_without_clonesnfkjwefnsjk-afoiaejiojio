//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define M 10 // number of math operations
#define N 5 // number of numbers to be used in each operation

// function to perform a math operation
void do_op(int *num1, int *num2, int *res, int op) {
  switch (op) {
    case 1: // addition
      *res = *num1 + *num2;
      break;
    case 2: // subtraction
      *res = *num1 - *num2;
      break;
    case 3: // multiplication
      *res = *num1 * *num2;
      break;
    case 4: // division
      if (*num2 == 0) {
        *res = 0;
      } else {
        *res = *num1 / *num2;
      }
      break;
    case 5: // modulus
      *res = fmod(*num1, *num2);
      break;
    default:
      *res = 0;
      break;
  }
}

int main() {
  int num1[N], num2[N], res[N];
  int i, j, op;

  // generate random numbers and math operations
  for (i = 0; i < N; i++) {
    num1[i] = rand() % 100;
    num2[i] = rand() % 100;
  }

  for (i = 0; i < M; i++) {
    op = rand() % 5; // generate random math operation
    for (j = 0; j < N; j++) {
      res[j] = 0;
    }
    do_op(num1, num2, res, op);
    for (j = 0; j < N; j++) {
      printf("%d ", res[j]);
    }
    printf("\n");
  }

  return 0;
}