//LLAMA2-13B DATASET v1.0 Category: Memory Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUMBER_OF_NUMBERS 10

int main() {
  // Generate a list of numbers
  int numbers[NUMBER_OF_NUMBERS] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

  // Initialize the memory array
  int memory[NUMBER_OF_NUMBERS];

  // Set the number of attempts
  int attempts = 3;

  // Start the game!
  printf("Welcome to C Memory Game Extravaganza! \n");
  printf("You have %d attempts to remember the numbers: \n", attempts);

  // Show the numbers, one by one, super fast! 🔥
  for (int i = 0; i < NUMBER_OF_NUMBERS; i++) {
    printf("%d ", numbers[i]);
    if (i % 2 == 0) {
      printf("🔥");
    }
    printf("\n");
  }

  // Ask the player to type in the numbers they remembered
  printf("Now, type in the numbers you remember, one per line: \n");

  // Check if the player remembered all the numbers correctly
  for (int i = 0; i < NUMBER_OF_NUMBERS; i++) {
    int number = numbers[i];
    if (memory[i] != number) {
      printf("Oops, you forgot %d! 😹\n", number);
      attempts--;
      if (attempts == 0) {
        printf("Game over! You scored %d out of %d. Better luck next time! 😢\n",
               memory[0], NUMBER_OF_NUMBERS);
        return 0;
      }
    }
  }

  // If the player remembered all the numbers correctly, YOU WIN! 🎉🎊
  printf("YOU WON! Congratulations! You scored %d out of %d. You're a memory master! 🎉🎊\n",
         memory[0], NUMBER_OF_NUMBERS);

  return 0;
}