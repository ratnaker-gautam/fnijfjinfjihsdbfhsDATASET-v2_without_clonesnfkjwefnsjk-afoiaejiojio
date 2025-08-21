//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_ANSWERS 5

typedef struct Oracle {
  char name[20];
  int age;
  char sign[20];
  int number;
  char answer[MAX_NUM_ANSWERS][20];
} Oracle;

Oracle oracle;

void initializeOracle() {
  time_t t = time(NULL);
  srand(t);

  oracle.name[0] = '\0';
  oracle.age = 0;
  oracle.sign[0] = '\0';
  oracle.number = 0;

  for (int i = 0; i < MAX_NUM_ANSWERS; i++) {
    oracle.answer[i][0] = '\0';
  }
}

void predictFuture() {
  int numAnswers = rand() % MAX_NUM_ANSWERS;

  for (int i = 0; i < numAnswers; i++) {
    oracle.answer[i][0] = 'A' + rand() % 26;
  }

  oracle.number = rand() % 11 + 1;
  oracle.sign[0] = 'A' + rand() % 12 + ' ';
}

int main() {
  initializeOracle();
  predictFuture();

  printf("Oracle's Name: %s\n", oracle.name);
  printf("Oracle's Age: %d\n", oracle.age);
  printf("Oracle's Sign: %s\n", oracle.sign);
  printf("Oracle's Number: %d\n", oracle.number);
  printf("Oracle's Answers:\n");

  for (int i = 0; i < oracle.number; i++) {
    printf("%s\n", oracle.answer[i]);
  }

  return 0;
}