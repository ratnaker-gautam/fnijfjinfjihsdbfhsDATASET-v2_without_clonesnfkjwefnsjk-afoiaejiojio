//Code Llama-13B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DNA_LENGTH 1000
#define MUTATION_PROB 0.01

typedef struct {
  char sequence[DNA_LENGTH];
} Genome;

void generate_genome(Genome *genome) {
  for (int i = 0; i < DNA_LENGTH; i++) {
    genome->sequence[i] = rand() % 4;
  }
}

void mutate_genome(Genome *genome) {
  for (int i = 0; i < DNA_LENGTH; i++) {
    if (rand() < MUTATION_PROB) {
      genome->sequence[i] = (genome->sequence[i] + 1) % 4;
    }
  }
}

int main() {
  srand(time(NULL));

  Genome genome1, genome2;
  generate_genome(&genome1);
  generate_genome(&genome2);

  for (int i = 0; i < 100; i++) {
    mutate_genome(&genome1);
    mutate_genome(&genome2);
  }

  printf("Genome 1: ");
  for (int i = 0; i < DNA_LENGTH; i++) {
    printf("%c", genome1.sequence[i] + 'A');
  }
  printf("\n");

  printf("Genome 2: ");
  for (int i = 0; i < DNA_LENGTH; i++) {
    printf("%c", genome2.sequence[i] + 'A');
  }
  printf("\n");

  return 0;
}