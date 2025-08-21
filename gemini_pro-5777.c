//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// List of conspiracy theories
char *conspiracy_theories[] = {
  "The moon landing was faked.",
  "The Earth is flat.",
  "9/11 was an inside job.",
  "JFK was assassinated by a lone gunman.",
  "Aliens exist and have visited Earth.",
  "Bigfoot is real.",
  "The Illuminati controls the world.",
  "The New World Order is coming.",
  "The world is going to end in 2012.",
  "The government is hiding the truth about UFOs."
};

// List of random facts
char *random_facts[] = {
  "The average person spends 3 hours a day on social media.",
  "The world's population is about 7.8 billion people.",
  "The Earth is about 4.5 billion years old.",
  "The sun is about 150 million kilometers away from Earth.",
  "The moon is about 384,400 kilometers away from Earth.",
  "The speed of light is about 299,792 kilometers per second.",
  "The human body is made up of about 60% water.",
  "The average human lifespan is about 79 years.",
  "The world's largest ocean is the Pacific Ocean.",
  "The world's highest mountain is Mount Everest."
};

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random conspiracy theory
  int conspiracy_theory_index = rand() % (sizeof(conspiracy_theories) / sizeof(char *));
  char *conspiracy_theory = conspiracy_theories[conspiracy_theory_index];

  // Generate a random fact
  int random_fact_index = rand() % (sizeof(random_facts) / sizeof(char *));
  char *random_fact = random_facts[random_fact_index];

  // Combine the conspiracy theory and the random fact
  char *combined_string = malloc(strlen(conspiracy_theory) + strlen(random_fact) + 3);
  sprintf(combined_string, "%s\nBecause %s.", conspiracy_theory, random_fact);

  // Print the combined string
  printf("%s", combined_string);

  // Free the allocated memory
  free(combined_string);

  return 0;
}