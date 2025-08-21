//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the main data structures
typedef struct {
  char *name;
  char *description;
} ConspiracyTheory;

// Define the list of conspiracy theories
ConspiracyTheory theories[] = {
  { "JFK Assassination", "John F. Kennedy was assassinated by a conspiracy of government officials and intelligence agencies." },
  { "9/11 Inside Job", "The September 11th terrorist attacks were orchestrated by the U.S. government." },
  { "Moon Landing Hoax", "The moon landing was faked by the U.S. government." },
  { "Flat Earth", "The Earth is flat, not round." },
  { "New World Order", "A secret cabal of elites is working to establish a global government." },
  { "Chemtrails", "Chemicals are being sprayed into the atmosphere by the government for nefarious purposes." },
  { "Illuminati", "A secret society of powerful individuals is controlling the world." },
  { "Bigfoot", "A large, ape-like creature roams the forests of North America." },
  { "Loch Ness Monster", "A giant creature lives in Loch Ness, Scotland." },
  { "Roswell UFO Incident", "A UFO crashed in Roswell, New Mexico in 1947 and was covered up by the government." }
};

// Define the number of conspiracy theories
#define NUM_THEORIES (sizeof(theories) / sizeof(ConspiracyTheory))

// Generate a random conspiracy theory
ConspiracyTheory *generate_conspiracy_theory() {
  // Get a random number between 0 and NUM_THEORIES - 1
  int index = rand() % NUM_THEORIES;

  // Return the conspiracy theory at the random index
  return &theories[index];
}

// Print a conspiracy theory
void print_conspiracy_theory(ConspiracyTheory *theory) {
  printf("%s: %s\n", theory->name, theory->description);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate 10 random conspiracy theories
  for (int i = 0; i < 10; i++) {
    ConspiracyTheory *theory = generate_conspiracy_theory();
    print_conspiracy_theory(theory);
  }

  return 0;
}