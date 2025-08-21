//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: calm
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 10

typedef struct AlienLanguage {
  char word[MAX_WORDS][20];
  int currentWordIndex;
} AlienLanguage;

AlienLanguage alienLanguage;

void initializeAlienLanguage() {
  alienLanguage.currentWordIndex = 0;
  for (int i = 0; i < MAX_WORDS; i++) {
    alienLanguage.word[i][0] = '\0';
  }
}

void addWordToAlienLanguage(char *word) {
  alienLanguage.word[alienLanguage.currentWordIndex][0] = '\0';
  strcpy(alienLanguage.word[alienLanguage.currentWordIndex], word);
  alienLanguage.currentWordIndex++;
}

char *translateWord(char *word) {
  for (int i = 0; i < alienLanguage.currentWordIndex; i++) {
    if (strcmp(word, alienLanguage.word[i]) == 0) {
      return alienLanguage.word[i];
    }
  }
  return NULL;
}

int main() {
  initializeAlienLanguage();
  addWordToAlienLanguage("Greetings");
  addWordToAlienLanguage("Human");
  addWordToAlienLanguage("Peace");

  char *translatedWord = translateWord("Peace");

  if (translatedWord) {
    printf("Translated word: %s\n", translatedWord);
  } else {
    printf("Word not found.\n");
  }

  return 0;
}