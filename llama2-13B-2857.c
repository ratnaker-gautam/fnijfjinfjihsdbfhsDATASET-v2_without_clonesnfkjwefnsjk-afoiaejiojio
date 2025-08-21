//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
  int secret_number = 0;
  char guess[50];
  int tries = 0;

  srand(time(NULL));

  printf("Welcome to the Mysterious Number Game! \n");
  printf("I am thinking of a number between 1 and 100. Can you guess it?\n");

  while (1) {
    // Generate a random number between 1 and 100
    int random_number = rand() % 100 + 1;

    // Check if the guess is correct
    if (random_number == secret_number) {
      break;
    }

    // Increment the number of tries
    tries++;

    // Ask the user for a guess
    printf("Guess a number between 1 and 100: ");
    fgets(guess, 50, stdin);

    // Check if the guess is correct
    if (strcmp(guess, "42") == 0) {
      secret_number = MAGIC_NUMBER;
      break;
    }

    // If the guess is not correct, print a hint
    if (tries > 10) {
      printf("HINT: The number is a prime number\n");
    }
  }

  if (secret_number == MAGIC_NUMBER) {
    printf("Congratulations! You guessed the mysterious number in %d tries!", tries);
  } else {
    printf("Too bad! The mysterious number was %d. Better luck next time!", secret_number);
  }

  return 0;
}