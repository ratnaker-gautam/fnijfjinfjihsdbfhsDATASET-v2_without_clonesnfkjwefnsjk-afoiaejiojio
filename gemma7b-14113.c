//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALIENS_LANGUAGE_DICTIONARY_SIZE 1024

typedef struct AlienLanguageWord {
  char *word;
  int translation;
} AlienLanguageWord;

AlienLanguageWord alienLanguageDictionary[ALIENS_LANGUAGE_DICTIONARY_SIZE];

void initializeAlienLanguageDictionary() {
  for (int i = 0; i < ALIENS_LANGUAGE_DICTIONARY_SIZE; i++) {
    alienLanguageDictionary[i].word = NULL;
    alienLanguageDictionary[i].translation = -1;
  }
}

void translateAlienLanguageWord(char *alienWord) {
  for (int i = 0; i < ALIENS_LANGUAGE_DICTIONARY_SIZE; i++) {
    if (strcmp(alienLanguageDictionary[i].word, alienWord) == 0) {
      printf("%d", alienLanguageDictionary[i].translation);
      return;
    }
  }

  printf("Translation not found");
}

int main() {
  initializeAlienLanguageDictionary();

  alienLanguageDictionary[0].word = "Skree";
  alienLanguageDictionary[0].translation = 42;

  alienLanguageDictionary[1].word = "Blork";
  alienLanguageDictionary[1].translation = 69;

  alienLanguageDictionary[2].word = "Zork";
  alienLanguageDictionary[2].translation = 1337;

  translateAlienLanguageWord("Skree");
  printf("\n");
  translateAlienLanguageWord("Blork");
  printf("\n");
  translateAlienLanguageWord("Zork");

  return 0;
}