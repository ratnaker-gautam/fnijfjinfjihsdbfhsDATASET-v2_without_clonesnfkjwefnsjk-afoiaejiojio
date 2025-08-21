//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible conspiracy theories
const char *conspiracy_theories[] = {
  "The moon landing was faked.",
  "Aliens are living among us.",
  "The government is controlling the weather.",
  "The Illuminati is a real organization.",
  "JFK was assassinated by the CIA.",
  "9/11 was an inside job.",
  "The Earth is flat.",
  "The Holocaust never happened.",
  "The Beatles were actually lizard people.",
  "Elvis Presley is still alive.",
};

// Define the possible evidence
const char *evidence[] = {
  "I saw it on the internet.",
  "My uncle works for the government and he told me.",
  "I have a friend who knows someone who knows someone who was there.",
  "I saw it in a documentary.",
  "I read it in a book.",
  "I had a dream about it.",
  "I just have a gut feeling.",
  "It's just common sense.",
  "Everyone knows it's true.",
  "The government is trying to cover it up.",
};

// Define the possible conclusions
const char *conclusions[] = {
  "The truth is out there.",
  "We are not alone.",
  "The government is lying to us.",
  "We need to wake up.",
  "The end is nigh.",
  "There is no hope.",
  "We are all doomed.",
  "I knew it all along.",
  "I'm not surprised.",
  "This is just the tip of the iceberg.",
};

// Generate a random conspiracy theory
void generate_conspiracy_theory() {
  // Get a random conspiracy theory
  int conspiracy_theory_index = rand() % (sizeof(conspiracy_theories) / sizeof(conspiracy_theories[0]));
  const char *conspiracy_theory = conspiracy_theories[conspiracy_theory_index];

  // Get a random piece of evidence
  int evidence_index = rand() % (sizeof(evidence) / sizeof(evidence[0]));
  const char *evidence_piece = evidence[evidence_index];

  // Get a random conclusion
  int conclusion_index = rand() % (sizeof(conclusions) / sizeof(conclusions[0]));
  const char *conclusion = conclusions[conclusion_index];

  // Print the conspiracy theory
  printf("**Conspiracy Theory:** %s\n", conspiracy_theory);
  printf("**Evidence:** %s\n", evidence_piece);
  printf("**Conclusion:** %s\n\n", conclusion);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate 10 random conspiracy theories
  for (int i = 0; i < 10; i++) {
    generate_conspiracy_theory();
  }

  return 0;
}