//LLAMA2-13B DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3
#define MAX_GUESS 10

// Global variables
int guessCount = 0;
int correctGuesses = 0;
char word[MAX_WORD_LENGTH];
char guess[MAX_WORD_LENGTH];

// Function to generate a random word
void generateWord() {
  int i;
  for (i = 0; i < MAX_WORD_LENGTH; i++) {
    word[i] = 'a' + (rand() % 26);
  }
}

// Function to check if a guess is correct
int checkGuess() {
  int i;
  for (i = 0; i < MAX_WORD_LENGTH; i++) {
    if (guess[i] != word[i]) {
      return 0;
    }
  }
  return 1;
}

// Main game loop
int main() {
  srand(time(NULL));

  // Generate the starting word
  generateWord();

  // Print the starting word
  printf("The word is: %s\n", word);

  // Game loop
  while (1) {
    // Print the current word and ask for a guess
    printf("Guess a letter: ");
    fgets(guess, MAX_WORD_LENGTH, stdin);

    // Check if the guess is correct
    if (checkGuess()) {
      // Print the correct guess and update the correct guesses count
      printf("Correct guess! You got %c\n", guess[0]);
      correctGuesses++;
    } else {
      // Print the incorrect guess and update the guess count
      printf("Incorrect guess. You tried %c\n", guess[0]);
      guessCount++;
    }

    // Check if the game is over
    if (guessCount >= MAX_GUESS) {
      printf("You ran out of guesses. The word was: %s\n", word);
      break;
    }
  }

  // Print the final score
  printf("You guessed %d letters correctly out of %d\n", correctGuesses, guessCount);

  return 0;
}