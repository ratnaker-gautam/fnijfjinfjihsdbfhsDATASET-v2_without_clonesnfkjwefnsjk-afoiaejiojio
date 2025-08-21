//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 100
#define MAX_GUESS 5

// Function to generate a random string
void generate_random_string(char *str) {
  int i, j;
  for (i = 0; i < MAX_STRING_LENGTH; i++) {
    str[i] = 'a' + (rand() % 26);
  }
}

// Function to check if a guess is correct
int check_guess(char *str, char guess) {
  int i;
  for (i = 0; i < MAX_STRING_LENGTH; i++) {
    if (str[i] != guess) {
      return 0;
    }
  }
  return 1;
}

int main() {
  // Generate a random string
  char str[MAX_STRING_LENGTH];
  generate_random_string(str);

  // Print the random string
  printf("Here's the random string: %s\n", str);

  // Ask the user to guess the string
  printf("Guess the string: ");

  // Get the user's guess
  char guess[MAX_GUESS];
  fgets(guess, MAX_GUESS, stdin);

  // Check if the guess is correct
  int correct = check_guess(str, guess[0]);

  // Print the result
  if (correct) {
    printf("Correct! The string was: %s\n", str);
  } else {
    printf("Incorrect. The string was: %s\n", str);
  }

  return 0;
}