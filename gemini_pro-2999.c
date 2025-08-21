//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the galaxy dimensions
#define GALAXY_WIDTH 1000
#define GALAXY_HEIGHT 1000

// Define the number of stars
#define NUM_STARS 1000

// Define the star data structure
typedef struct {
  int x;
  int y;
  int size;
  char* name;
} star;

// Create the galaxy
star* galaxy[GALAXY_WIDTH][GALAXY_HEIGHT];

// Initialize the galaxy
void initGalaxy() {
  // Set all the stars to NULL
  for (int i = 0; i < GALAXY_WIDTH; i++) {
    for (int j = 0; j < GALAXY_HEIGHT; j++) {
      galaxy[i][j] = NULL;
    }
  }

  // Create the stars
  for (int i = 0; i < NUM_STARS; i++) {
    // Get a random position for the star
    int x = rand() % GALAXY_WIDTH;
    int y = rand() % GALAXY_HEIGHT;

    // Get a random size for the star
    int size = rand() % 10 + 1;

    // Create the star
    star* newStar = malloc(sizeof(star));
    newStar->x = x;
    newStar->y = y;
    newStar->size = size;

    // Get a random name for the star
    char* name = malloc(10);
    for (int i = 0; i < 10; i++) {
      name[i] = 'a' + rand() % 26;
    }

    // Set the star's name
    newStar->name = name;

    // Add the star to the galaxy
    galaxy[x][y] = newStar;
  }
}

// Print the galaxy
void printGalaxy() {
  // Print the galaxy header
  printf("  ");
  for (int i = 0; i < GALAXY_WIDTH; i++) {
    printf("%d ", i);
  }
  printf("\n");

  // Print the galaxy rows
  for (int i = 0; i < GALAXY_HEIGHT; i++) {
    printf("%d ", i);
    for (int j = 0; j < GALAXY_WIDTH; j++) {
      if (galaxy[j][i] != NULL) {
        printf("* ");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }
}

// Free the galaxy
void freeGalaxy() {
  // Free each star
  for (int i = 0; i < GALAXY_WIDTH; i++) {
    for (int j = 0; j < GALAXY_HEIGHT; j++) {
      if (galaxy[i][j] != NULL) {
        free(galaxy[i][j]->name);
        free(galaxy[i][j]);
      }
    }
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the galaxy
  initGalaxy();

  // Print the galaxy
  printGalaxy();

  // Free the galaxy
  freeGalaxy();

  return 0;
}