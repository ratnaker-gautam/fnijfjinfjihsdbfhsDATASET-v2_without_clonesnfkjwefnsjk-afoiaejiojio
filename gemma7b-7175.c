//Gemma-7B DATASET v1.0 Category: Memory Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_WORDS 10
#define MAX_GUESSES 5

char **words;
int numWords = 0;
int guessesLeft = MAX_GUESSES;

void initializeWords() {
  words = malloc(MAX_WORDS * sizeof(char *));
  for (int i = 0; i < MAX_WORDS; i++) {
    words[i] = NULL;
  }
  numWords = 0;
}

int main() {
  initializeWords();

  // Add words to the list
  words[numWords++] = "apple";
  words[numWords++] = "banana";
  words[numWords++] = "orange";
  words[numWords++] = "grapefruit";

  // Start the game
  guessWord();

  return 0;
}

void guessWord() {
  char guessWord[20];
  printf("Guess a word: ");
  scanf("%s", guessWord);

  // Check if the word is in the list
  int isWordFound = 0;
  for (int i = 0; i < numWords; i++) {
    if (strcmp(guessWord, words[i]) == 0) {
      isWordFound = 1;
      break;
    }
  }

  // Check if the guess was correct
  if (isWordFound) {
    printf("You guessed the word: %s\n", guessWord);
  } else {
     guessesLeft--;
    if (guessesLeft == 0) {
      printf("Game over. The answer was: %s\n", words[0]);
    } else {
      printf("Incorrect guess. You have %d guesses left.\n", guessesLeft);
    }
  }
}