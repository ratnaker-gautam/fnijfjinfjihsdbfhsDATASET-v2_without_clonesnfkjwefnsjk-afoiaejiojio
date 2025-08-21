//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100

typedef struct Word {
  char *word;
  int frequency;
} Word;

Word words[MAX_WORDS];

void initializeWords() {
  for (int i = 0; i < MAX_WORDS; i++) {
    words[i].word = NULL;
    words[i].frequency = 0;
  }
}

void addWord(char *word) {
  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].word == NULL) {
      words[i].word = malloc(strlen(word) + 1);
      strcpy(words[i].word, word);
      words[i].frequency = 1;
      return;
    } else if (strcmp(words[i].word, word) == 0) {
      words[i].frequency++;
      return;
    }
  }
  // If no space or word match, allocate new memory
  initializeWords();
  addWord(word);
}

int main() {
  initializeWords();
  addWord("C");
  addWord("Typing");
  addWord("Speed");
  addWord("Test");
  addWord("Programming");

  printf("Word list:");
  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].word) {
      printf(" %s (%d)", words[i].word, words[i].frequency);
    }
  }

  return 0;
}