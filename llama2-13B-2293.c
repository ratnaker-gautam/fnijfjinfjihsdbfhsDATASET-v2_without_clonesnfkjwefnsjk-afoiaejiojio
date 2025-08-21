//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAGIC_CONSTANT 42
#define MIN_INPUT_LENGTH 5
#define MAX_INPUT_LENGTH 20

void generate_random_math_problems(int *arr, int size) {
  int i, j, num1, num2, op, answer;
  srand(time(NULL));
  for (i = 0; i < size; i++) {
    num1 = rand() % 10 + 1;
    num2 = rand() % 10 + 1;
    op = rand() % 3 + 1;
    switch (op) {
      case 1:
        arr[i] = num1 + num2;
        break;
      case 2:
        arr[i] = num1 * num2;
        break;
      case 3:
        arr[i] = num1 - num2;
        break;
      default:
        arr[i] = num1 / num2;
        break;
    }
  }
}

int solve_math_problems(int *arr, int size) {
  int i, correct = 0;
  for (i = 0; i < size; i++) {
    if (arr[i] == (int)((double)arr[i] / 10.0)) {
      correct++;
    }
  }
  return correct;
}

int main() {
  int arr[MAX_INPUT_LENGTH];
  int size = MIN_INPUT_LENGTH;
  generate_random_math_problems(arr, size);
  int correct = solve_math_problems(arr, size);
  printf("Correct answers: %d/%d (%d%%)\n", correct, size,
          (correct * 100) / size);
  return 0;
}