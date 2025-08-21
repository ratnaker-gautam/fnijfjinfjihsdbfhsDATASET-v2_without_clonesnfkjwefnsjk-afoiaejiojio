//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3
#define MAX_GUESSES 6

// Declare global variables
int correctGuesses = 0;
int incorrectGuesses = 0;
int currentWordLength = 0;
int wordLengthRange = 0;
char currentWord[MAX_WORD_LENGTH];
char guessedWord[MAX_WORD_LENGTH];

// Function to generate a random word
void generateRandomWord() {
  int i = 0;
  char randomChar;

  do {
    randomChar = (char)('a' + (rand() % 26));
    currentWord[i] = randomChar;
    i++;
  } while (i < MAX_WORD_LENGTH && currentWord[i - 1] != ' ');

  currentWord[i] = '\0';
}

// Function to check if a guess is correct
int checkIfGuessIsCorrect(char guessedWord[]) {
  int i = 0;
  int correct = 0;

  while (i < MAX_WORD_LENGTH && guessedWord[i] != '\0') {
    if (guessedWord[i] == currentWord[i]) {
      correct++;
    }
    i++;
  }

  return correct;
}

// Function to print the correct word and update the score
void printCorrectWordAndScore() {
  printf("Correct word: %s\n", currentWord);
  printf("Correct guesses: %d\n", correctGuesses);
  printf("Incorrect guesses: %d\n", incorrectGuesses);
  printf("Score: %d/6\n", correctGuesses * 10);
}

// Main game loop
int main() {
  srand(time(NULL));

  generateRandomWord();

  while (1) {
    // Print the current word and ask for a guess
    printf("Word: %s\n", currentWord);
    printf("Guess a letter: ");

    // Read a letter from the user
    char guessedLetter = getchar();

    // Check if the guess is correct
    int guessIsCorrect = checkIfGuessIsCorrect(guessedLetter);

    // Update the score and print the correct word
    if (guessIsCorrect) {
      correctGuesses++;
      printCorrectWordAndScore();
    } else {
      incorrectGuesses++;
      printf("Incorrect guess. Try again.\n");
    }

    // Check if the user wants to continue
    char continuePlaying = getchar();

    if (continuePlaying == 'q') {
      break;
    }
  }

  return 0;
}