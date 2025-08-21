//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000

typedef struct {
  char symbol;
  int count;
} Symbol;

Symbol symbols[26] = {
  {'A', 0}, {'B', 0}, {'C', 0}, {'D', 0}, {'E', 0}, {'F', 0}, {'G', 0}, {'H', 0},
  {'I', 0}, {'J', 0}, {'K', 0}, {'L', 0}, {'M', 0}, {'N', 0}, {'O', 0}, {'P', 0},
  {'Q', 0}, {'R', 0}, {'S', 0}, {'T', 0}, {'U', 0}, {'V', 0}, {'W', 0}, {'X', 0}, {'Y', 0}, {'Z', 0}, {' ', 0}
};

void generateRandomString(char *str, int length) {
  int i;
  for (i = 0; i < length; i++) {
    str[i] = (char)('A' + (rand() % 26));
  }
  str[length] = '\0';
}

void printSymbols() {
  int i;
  for (i = 0; i < 27; i++) {
    printf("%c: %d\n", symbols[i].symbol, symbols[i].count);
  }
}

void test(char *string) {
  int i;
  for (i = 0; i < strlen(string); i++) {
    symbols[(int)string[i] - 65].count++;
  }
}

int main() {
  char string[N];
  clock_t start, end;
  double duration;

  srand(time(NULL));

  generateRandomString(string, N);

  start = clock();
  test(string);
  end = clock();

  duration = (double)(end - start) / CLOCKS_PER_SEC;

  printf("Typing Speed: %s\n", string);
  printf("Time Taken: %.6f seconds\n", duration);
  printf("Symbol Count:\n");
  printSymbols();

  return 0;
}