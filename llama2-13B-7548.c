//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define LEN 100
#define STRING_LEN 50

int main() {
  int i, j, k, l;
  char str[STRING_LEN];
  char arr[LEN][STRING_LEN];
  char ans[LEN][STRING_LEN];
  int score = 0;
  int correct = 0;
  int wrong = 0;

  srand(time(NULL));

  for (i = 0; i < LEN; i++) {
    for (j = 0; j < STRING_LEN; j++) {
      arr[i][j] = 'A' + (rand() % 26);
    }
  }

  for (i = 0; i < LEN; i++) {
    for (j = 0; j < STRING_LEN; j++) {
      ans[i][j] = 'A' + (rand() % 26);
    }
  }

  for (i = 0; i < LEN; i++) {
    for (j = 0; j < STRING_LEN; j++) {
      if (arr[i][j] == ans[i][j]) {
        correct++;
      } else {
        wrong++;
      }
    }
  }

  for (i = 0; i < LEN; i++) {
    for (j = 0; j < STRING_LEN; j++) {
      printf("%c%c", arr[i][j], ans[i][j]);
    }
    printf("\n");
  }

  printf("Correct: %d\n", correct);
  printf("Wrong: %d\n", wrong);

  return 0;
}