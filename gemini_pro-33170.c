//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 100

typedef struct {
  char *name;
  double plausibility;
  char *evidence;
} ConspiracyTheory;

ConspiracyTheory theories[MAX_THEORIES];
int num_theories = 0;

void add_theory(char *name, double plausibility, char *evidence) {
  theories[num_theories].name = strdup(name);
  theories[num_theories].plausibility = plausibility;
  theories[num_theories].evidence = strdup(evidence);
  num_theories++;
}

void print_theory(ConspiracyTheory theory) {
  printf("%s (%f)\n", theory.name, theory.plausibility);
  printf("Evidence: %s\n", theory.evidence);
  printf("\n");
}

void print_theories() {
  for (int i = 0; i < num_theories; i++) {
    print_theory(theories[i]);
  }
}

int main() {
  srand(time(NULL));

  add_theory("The Earth is flat", 0.01, "I saw a picture of the Earth from space and it looked flat.");
  add_theory("The moon landing was faked", 0.05, "The American flag was waving in the wind, but there's no wind on the moon.");
  add_theory("Aliens are among us", 0.1, "I saw a strange object in the sky that I couldn't identify.");
  add_theory("The government is controlled by a secret cabal", 0.2, "I heard a rumor that the president is a member of the Illuminati.");
  add_theory("We are living in a simulation", 0.3, "The world is too perfect to be real.");

  int num_to_print = rand() % num_theories + 1;

  printf("Here are %d random conspiracy theories:\n", num_to_print);

  for (int i = 0; i < num_to_print; i++) {
    int index = rand() % num_theories;

    print_theory(theories[index]);
  }

  return 0;
}