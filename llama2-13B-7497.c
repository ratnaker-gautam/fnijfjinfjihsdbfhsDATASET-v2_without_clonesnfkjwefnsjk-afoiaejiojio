//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 100
#define MIN_GUESS 1
#define MAX_GUESS 100

// Global variables
char secret_word[MAX_STRING_LENGTH];
int guesses_made = 0;

// Function to generate a random word
void generate_secret_word() {
  srand(time(NULL));
  int i;
  for (i = 0; i < MAX_STRING_LENGTH; i++) {
    secret_word[i] = 'a' + (rand() % 26);
  }
}

// Function to print the current state of the game
void print_state() {
  printf("Guesses made: %d\n", guesses_made);
  printf("Secret word: %s\n", secret_word);
}

// Function to print the outcome of a guess
void print_outcome(int guess) {
  if (guess == 0) {
    printf("You guessed correctly! The secret word was: %s\n", secret_word);
  } else {
    printf("Oops, that's not correct. The secret word was: %s\n", secret_word);
  }
}

int main() {
  generate_secret_word();
  print_state();

  while (1) {
    int guess = getchar();
    if (guess == EOF) {
      break;
    }

    // Check if the user guessed the word correctly
    if (strchr(secret_word, guess) != NULL) {
      guesses_made++;
      print_outcome(guess);
    } else {
      print_outcome(guess);
    }
  }

  printf("Game over! You made %d guesses.\n", guesses_made);
  return 0;
}