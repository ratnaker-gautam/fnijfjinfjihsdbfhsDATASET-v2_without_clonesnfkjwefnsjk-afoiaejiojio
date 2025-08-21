//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 25

typedef struct AlienWord {
  char word[MAX_WORD_LENGTH];
  int meaning;
} AlienWord;

AlienWord alienWords[MAX_WORDS];

void translateAlien(char *alienPhrase) {
  char *words = strtok(alienPhrase, " ");
  int i = 0;

  while (words) {
    AlienWord word;

    strcpy(word.word, words);
    word.meaning = translateWord(word.word);

    alienWords[i++] = word;
    words = strtok(NULL, " ");
  }

  printTranslation();
}

int translateWord(char *word) {
  for (int i = 0; i < MAX_WORDS; i++) {
    if (strcmp(word, alienWords[i].word) == 0) {
      return alienWords[i].meaning;
    }
  }

  return -1;
}

void printTranslation() {
  printf("Translation:\n");

  for (int i = 0; i < MAX_WORDS; i++) {
    printf("%s - %d\n", alienWords[i].word, alienWords[i].meaning);
  }
}

int main() {
  translateAlien("Tr'kl'k' th'bl'z v'x'k' t'sr'w'g!");

  return 0;
}