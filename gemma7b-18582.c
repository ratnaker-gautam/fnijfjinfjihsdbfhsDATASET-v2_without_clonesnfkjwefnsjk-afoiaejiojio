//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: sophisticated
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 1000

typedef struct Word {
  char word[20];
  int frequency;
} Word;

Word words[MAX_WORDS];

void insertWord(char *word) {
  int i = 0;
  for (; i < MAX_WORDS && words[i].word[0] != '\0'; i++) {}
  strcpy(words[i].word, word);
  words[i].frequency = 1;
}

void updateWordFrequency(char *word) {
  int i = 0;
  for (; i < MAX_WORDS && words[i].word[0] != '\0'; i++) {
    if (strcmp(words[i].word, word) == 0) {
      words[i].frequency++;
    }
  }
}

int main() {
  clock_t start, end;
  double timeTaken;

  insertWord("Hello");
  insertWord("World");
  insertWord("Test");
  insertWord("This");
  insertWord("Is");
  insertWord("A");
  insertWord("Sentence");

  start = clock();

  for (int i = 0; i < 100000; i++) {
    updateWordFrequency("Hello");
  }

  end = clock();

  timeTaken = (double)(end - start) / CLOCKS_PER_SEC;

  printf("Time taken: %.2lf seconds\n", timeTaken);

  return 0;
}