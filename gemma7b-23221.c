//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: creative
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct Word {
  char *word;
  int frequency;
} Word;

Word words[MAX_WORDS];

void addWord(char *word) {
  int i = 0;
  for (i = 0; i < MAX_WORDS; i++) {
    if (words[i].word == NULL) {
      words[i].word = strdup(word);
      words[i].frequency = 1;
      return;
    } else if (strcmp(words[i].word, word) == 0) {
      words[i].frequency++;
      return;
    }
  }

  printf("Error: Word limit exceeded.\n");
}

void printWordFrequency() {
  int i = 0;
  printf("Word frequency:\n");
  for (i = 0; i < MAX_WORDS; i++) {
    if (words[i].word) {
      printf("%s: %d\n", words[i].word, words[i].frequency);
    }
  }
}

int main() {
  addWord("apple");
  addWord("banana");
  addWord("orange");
  addWord("apple");
  addWord("grapefruit");
  addWord("mango");

  printWordFrequency();

  return 0;
}