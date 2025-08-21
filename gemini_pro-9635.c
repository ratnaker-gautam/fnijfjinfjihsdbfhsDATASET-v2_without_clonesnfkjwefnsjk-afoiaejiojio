//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
  int numbers[75];
  int drawn[75];
  int i, j, k, n, m;

  srand(time(NULL));

  for (i = 0; i < 75; i++) {
    numbers[i] = i + 1;
    drawn[i] = 0;
  }

  for (i = 0; i < 75; i++) {
    j = rand() % 75;
    k = numbers[i];
    numbers[i] = numbers[j];
    numbers[j] = k;
  }

  for (i = 0; i < 75; i++) {
    printf("%2d  ", numbers[i]);
    if ((i + 1) % 5 == 0) {
      puts("");
    }
  }

  puts("");

  for (i = 0; i < 75; i++) {
    printf("%2d  ", drawn[i]);
    if ((i + 1) % 5 == 0) {
      puts("");
    }
  }

  puts("");

  for (i = 0; i < 75; i++) {
    n = rand() % 75;
    m = drawn[i];
    drawn[i] = drawn[n];
    drawn[n] = m;
  }

  for (i = 0; i < 75; i++) {
    printf("%2d  ", numbers[i]);
    if ((i + 1) % 5 == 0) {
      puts("");
    }
  }

  puts("");

  for (i = 0; i < 75; i++) {
    printf("%2d  ", drawn[i]);
    if ((i + 1) % 5 == 0) {
      puts("");
    }
  }

  return 0;
}