//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *name;
  char *description;
} ConspiracyTheory;

ConspiracyTheory theories[] = {
  {
    "The moon landing was faked",
    "The United States government faked the moon landing in order to win the space race against the Soviet Union."
  },
  {
    "9/11 was an inside job",
    "The United States government was involved in the 9/11 attacks in order to justify invading Iraq."
  },
  {
    "Elvis is still alive",
    "Elvis Presley did not die in 1977 and is still alive."
  },
  {
    "The Earth is flat",
    "The Earth is not a globe, but a flat disc."
  },
  {
    "The government is controlled by aliens",
    "The United States government is controlled by aliens from another planet."
  },
  {
    "The CIA killed JFK",
    "The Central Intelligence Agency was involved in the assassination of John F. Kennedy."
  },
  {
    "The Federal Reserve is a private bank",
    "The Federal Reserve is not a government agency, but a private bank that controls the United States dollar."
  },
  {
    "The Illuminati is real",
    "The Illuminati is a secret society that controls the world."
  },
  {
    "The New World Order is coming",
    "The New World Order is a planned global government that will control the world."
  },
  {
    "The Matrix is real",
    "The world we live in is a computer simulation."
  }
};

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random conspiracy theory
  int index = rand() % (sizeof(theories) / sizeof(ConspiracyTheory));
  ConspiracyTheory theory = theories[index];

  // Print the conspiracy theory
  printf("%s\n", theory.name);
  printf("%s\n", theory.description);

  return 0;
}