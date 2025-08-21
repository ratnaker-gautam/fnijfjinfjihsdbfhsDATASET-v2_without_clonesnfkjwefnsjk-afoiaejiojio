//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
const int MAGIC_NUMBER = 42;
int secret_number = 0;
int guess = 0;
int attempts = 0;

// Function to generate a random number between 1 and 10
int generate_random_number() {
  return (rand() % 10) + 1;
}

// Function to check if the guess is correct
int check_guess(int guess) {
  return (guess == secret_number);
}

// Function to simulate a surprise
void surprise(int guess) {
  if (check_guess(guess)) {
    printf("WOW! You guessed it right! The secret number is %d!\n", secret_number);
  } else {
    printf("O_O Oh my gosh, you didn't guess it! The secret number is %d!\n", secret_number);
  }
}

int main() {
  srand(time(NULL)); // seed the random number generator

  // Initialize the secret number
  secret_number = generate_random_number();

  // Display the secret number
  printf("The secret number is %d!\n", secret_number);

  // Loop until the user guesses correctly
  while (1) {
    // Generate a new random number for the guess
    guess = generate_random_number();

    // Check if the guess is correct
    if (check_guess(guess)) {
      break; // if the guess is correct, break out of the loop
    }

    // Increment the number of attempts
    attempts++;

    // Simulate a surprise
    surprise(guess);
  }

  // Display the final result
  printf("You guessed it right after %d attempts!\n", attempts);

  return 0;
}