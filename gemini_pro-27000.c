//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define a struct to represent a conspiracy theory
struct conspiracy_theory {
  char *description;
  int credibility;
};

// Define an array of conspiracy theories
struct conspiracy_theory theories[] = {
  {"The Earth is flat", 1},
  {"The moon landing was faked", 2},
  {"Aliens are living among us", 3},
  {"The government is hiding the truth about UFOs", 4},
  {"The Illuminati is controlling the world", 5},
  {"We are living in a simulation", 6},
  {"The world is ending in 2012", 7},
  {"The CIA killed JFK", 8},
  {"The Loch Ness Monster is real", 9},
  {"Bigfoot is real", 10}
};

// Get a random conspiracy theory from the array
struct conspiracy_theory get_random_theory() {
  // Seed the random number generator
  srand(time(NULL));

  // Get a random index into the array
  int index = rand() % (sizeof(theories) / sizeof(struct conspiracy_theory));

  // Return the conspiracy theory at the random index
  return theories[index];
}

// Print a conspiracy theory
void print_theory(struct conspiracy_theory theory) {
  printf("Description: %s\n", theory.description);
  printf("Credibility: %d\n", theory.credibility);
  printf("\n");
}

// Generate a random conspiracy theory and print it to the console
int main() {
  // Get a random conspiracy theory
  struct conspiracy_theory theory = get_random_theory();

  // Print the conspiracy theory
  print_theory(theory);

  return 0;
}