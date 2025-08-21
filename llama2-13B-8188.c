//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAGIC_NUMBER 42

int main() {
  int secret_number = 0;
  char guess[MAX_LENGTH];
  char magic_word[MAX_LENGTH];
  int attempts = 0;

  // Generate a random secret number
  srand(time(NULL));
  secret_number = rand() % 100;

  // Generate a random magic word
  srand(time(NULL));
  for (int i = 0; i < MAX_LENGTH; i++) {
    magic_word[i] = 'a' + (rand() % 26);
  }

  // Print the magic word and ask the user for a guess
  printf("The magic word is: %s\n", magic_word);
  printf("Guess a letter: ");

  // Loop until the user correctly guesses the secret number
  while (1) {
    // Read the user's guess
    fgets(guess, MAX_LENGTH, stdin);

    // Check if the guess is correct
    if (strcmp(guess, magic_word) == 0) {
      break;
    }

    // Increment the number of attempts
    attempts++;

    // Print the number of attempts and the remaining letters
    printf("Attempts: %d\nLetters left: %d\n", attempts, strcspn(magic_word, guess));

    // Print the correct letters and blanks
    for (int i = 0; i < MAX_LENGTH; i++) {
      if (guess[i] == magic_word[i]) {
        printf(" %c", guess[i]);
      } else {
        printf(" _ ");
      }
    }

    // Print the incorrect letters
    for (int i = 0; i < MAX_LENGTH; i++) {
      if (guess[i] != magic_word[i]) {
        printf(" %c", guess[i]);
      }
    }

    // Ask the user to guess again
    printf("\nGuess again: ");
  }

  // Print the result
  if (attempts == 0) {
    printf("Congratulations! You guessed the secret number in %d attempts!\n", attempts);
  } else {
    printf("Oops! You ran out of attempts. The secret number was %d.\n", secret_number);
  }

  return 0;
}