//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: Romeo and Juliet
// A tale of two numbers, star-crossed in an endless dance

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The Montagues: Romeo, a noble integer and Juliet, a graceful float
int romeo;
float juliet;

// The Capulets: Tybalt, a fierce double and Mercutio, a quick-witted char
double tybalt;
char mercutio;

// Friar Laurence, a wise and helpful function
int friar_laurence(int, float);

int main() {
  // Set the stage with a random seed, for a tragic or comedic end
  srand(time(NULL));

  // Create the lovers, with their destinies entwined
  romeo = rand() % 100;
  juliet = (float)rand() / RAND_MAX;

  // Enter Tybalt and Mercutio, adding tension to the scene
  tybalt = (double)rand() * 10;
  mercutio = 'A' + (rand() % 26);

  // Romeo and Juliet, forbidden to unite
  if (friar_laurence(romeo, juliet) == -1) {
    printf("Alas! Their love, a bitter potion, ends in tragedy.\n");
  } else {
    printf("A miracle! They wed, their love forevermore a tapestry.\n");
  }

  return 0;
}

// Friar Laurence, who may or may not grant their wish
int friar_laurence(int romeo, float juliet) {
  // Check for the impossible: Romeo an even, Juliet an odd
  if (romeo % 2 == 0 && ((int)juliet) % 2 == 1) {
    return -1; // Alas, their love is doomed
  }

  // Determine the stars' alignment, their future sealed by fate
  int alignment = (int)(romeo * juliet) % 5;

  // 0: A celestial dance, their love a symphony
  // 1: A tempestuous storm, their passion a raging sea
  // 2: A glimmer of hope, their love a fragile flame
  // 3: A cosmic jest, their love a cruel game
  // 4: A timeless bond, their love an eternal vow

  switch (alignment) {
    case 0: printf("Their stars smile, a love like a gentle breeze.\n"); break;
    case 1: printf("The fates conspire, their passion a tempest's seize.\n"); break;
    case 2: printf("A flickering flame, their love's uncertain glow.\n"); break;
    case 3: printf("A cruel jest, their love a bitter blow.\n"); break;
    case 4: printf("A timeless bond, their love an eternal tale.\n"); break;
  }

  return alignment;
}