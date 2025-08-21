//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define NUM_CONSPIRACIES 100

// Conspiracy theory structure
typedef struct {
  char *name;
  char *description;
  int believability;
} ConspiracyTheory;

// Array of conspiracy theories
ConspiracyTheory conspiracies[NUM_CONSPIRACIES] = {
  {"9/11 was an inside job", "The US government was behind the 9/11 attacks", 7},
  {"The moon landing was faked", "The moon landing was a hoax staged by the US government", 6},
  {"Elvis Presley is still alive", "Elvis Presley faked his death and is still alive today", 5},
  {"Bigfoot is real", "Bigfoot is a real creature that lives in the forests of North America", 4},
  {"The government is tracking our every move", "The government is using technology to track our every move", 3},
  {"The Earth is flat", "The Earth is not a sphere, but is instead a flat disk", 2},
  {"The Illuminati controls the world", "The Illuminati is a secret society that controls the world", 1},
  {"The CIA is behind the assassination of JFK", "The CIA was behind the assassination of John F. Kennedy", 8},
  {"The aliens are coming", "Aliens are coming to Earth to take over", 9},
  {"The end of the world is coming", "The end of the world is coming soon", 10}
};

// Function to generate a random conspiracy theory
ConspiracyTheory generate_conspiracy_theory() {
  // Get a random number between 0 and NUM_CONSPIRACIES - 1
  int random_number = rand() % NUM_CONSPIRACIES;

  // Return the conspiracy theory at the random index
  return conspiracies[random_number];
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random conspiracy theory
  ConspiracyTheory conspiracy_theory = generate_conspiracy_theory();

  // Print the conspiracy theory
  printf("Did you know that %s? That's %d out of 10 on the believability scale!\n", conspiracy_theory.name, conspiracy_theory.believability);

  return 0;
}