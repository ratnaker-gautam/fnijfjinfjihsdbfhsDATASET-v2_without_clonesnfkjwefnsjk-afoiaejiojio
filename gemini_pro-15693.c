//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the canvas size
#define WIDTH 80
#define HEIGHT 25

// Define the character set
char characters[] = " .,-~:;=*#%@";

// Define the number of characters to use
#define NUM_CHARACTERS (sizeof(characters) - 1)

// Define the maximum number of iterations
#define MAX_ITERATIONS 1000000

// Define the probability of a character being replaced
#define PROBABILITY 0.01

// Define the seed for the random number generator
#define SEED 42

// Main function
int main() {
  // Initialize the random number generator
  srand(SEED);

  // Create the canvas
  char canvas[WIDTH][HEIGHT];

  // Initialize the canvas
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      canvas[i][j] = ' ';
    }
  }

  // Iterate over the canvas
  for (int i = 0; i < MAX_ITERATIONS; i++) {
    // Get a random position on the canvas
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    // Get a random character
    char character = characters[rand() % NUM_CHARACTERS];

    // Replace the character at the random position
    canvas[x][y] = character;

    // Check if the probability of a character being replaced has been met
    if (rand() % 100 < PROBABILITY * 100) {
      // Get a random position on the canvas
      int x = rand() % WIDTH;
      int y = rand() % HEIGHT;

      // Get a random character
      char character = characters[rand() % NUM_CHARACTERS];

      // Replace the character at the random position
      canvas[x][y] = character;
    }
  }

  // Print the canvas
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", canvas[i][j]);
    }
    printf("\n");
  }

  return 0;
}