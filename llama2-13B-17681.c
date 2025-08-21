//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define some constants and variables
const int MAGIC_NUMBER = 42;
const int MAX_GUESSES = 10;
int guesses = 0;
int correct = 0;

// Function to generate a random number between 1 and 10
int random_number() {
  return (rand() % 10) + 1;
}

// Function to check if a guess is correct
int is_correct(int guess) {
  return (guess == MAGIC_NUMBER) ? 1 : 0;
}

// Main game loop
int main() {
  // Print the welcome message
  printf("Welcome to the Magic Number Game! 🎉\n");

  // Print the rules
  printf("Your goal is to guess the magic number, which is between 1 and 10.\n");
  printf("You have %d guesses left.\n", MAX_GUESSES);

  // Start the game loop
  while (guesses < MAX_GUESSES) {
    // Generate a random number between 1 and 10
    int random_num = random_number();

    // Print the current guess
    printf("My guess is %d. 🤔\n", random_num);

    // Check if the guess is correct
    if (is_correct(random_num)) {
      // If correct, print a cheerful message!
      printf("Yay! You guessed it correctly! 🎉\n");
      correct++;
    } else {
      // If incorrect, print a helpful hint
      printf("Oops, that's not correct. 😔 Try again!\n");
    }

    // Increment the number of guesses
    guesses++;
  }

  // Print the final score
  printf("You guessed %d out of %d correctly. 📝\n", correct, MAX_GUESSES);

  // Print the goodbye message
  printf("Thanks for playing the Magic Number Game! 👋\n");

  return 0;
}