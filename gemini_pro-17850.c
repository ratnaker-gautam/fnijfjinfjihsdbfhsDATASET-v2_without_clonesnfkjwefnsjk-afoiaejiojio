//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

// Define the galaxy of numbers
#define GALAXY_SIZE 1000000

// Define the starship that will sort the galaxy
#define STARSHIP_SIZE 100

// Create the galaxy of numbers
int galaxy[GALAXY_SIZE];

// Create the starship that will sort the galaxy
int starship[STARSHIP_SIZE];

// Function to generate the galaxy of numbers
void generate_galaxy() {
  for (int i = 0; i < GALAXY_SIZE; i++) {
    galaxy[i] = rand() % 1000000;
  }
}

// Function to sort the galaxy of numbers
void sort_galaxy() {
  // Initialize the starship
  for (int i = 0; i < STARSHIP_SIZE; i++) {
    starship[i] = 0;
  }

  // Iterate over the galaxy
  for (int i = 0; i < GALAXY_SIZE; i++) {
    // Find the star in the starship that is less than or equal to the current number
    int j = 0;
    while (j < STARSHIP_SIZE && starship[j] <= galaxy[i]) {
      j++;
    }

    // Shift the stars in the starship to make room for the current number
    for (int k = STARSHIP_SIZE - 1; k > j; k--) {
      starship[k] = starship[k - 1];
    }

    // Insert the current number into the starship
    starship[j] = galaxy[i];
  }
}

// Function to print the galaxy of numbers
void print_galaxy() {
  for (int i = 0; i < GALAXY_SIZE; i++) {
    printf("%d ", galaxy[i]);
  }
  printf("\n");
}

// Function to print the starship
void print_starship() {
  for (int i = 0; i < STARSHIP_SIZE; i++) {
    printf("%d ", starship[i]);
  }
  printf("\n");
}

// Main function
int main() {
  // Generate the galaxy of numbers
  generate_galaxy();

  // Sort the galaxy of numbers
  sort_galaxy();

  // Print the sorted galaxy of numbers
  print_galaxy();

  return 0;
}