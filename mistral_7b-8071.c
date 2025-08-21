//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENome_SIZE 10000
#define ALPHABET_SIZE 4
#define MUTATION_RATE 0.01

typedef struct genome {
    char base[MAX_GENome_SIZE];
    int length;
} Genome;

void mutateGenome(Genome* genome) {
    int pos = rand() % genome->length;
    genome->base[pos] = (genome->base[pos] == 'A') ? 'T' : 'A';
}

Genome createGenome() {
    Genome genome;
    genome.length = rand() % (MAX_GENome_SIZE / 2) * 2 + 1;
    for (int i = 0; i < genome.length; i++) {
        genome.base[i] = 'A' + (rand() % ALPHABET_SIZE);
    }
    return genome;
}

void printGenome(Genome genome) {
    printf("Genome length: %d\n", genome.length);
    printf("Genome sequence: ");
    for (int i = 0; i < genome.length; i++) {
        printf("%c", genome.base[i]);
    }
    printf("\n");
}

Genome simulateEvolution(Genome parent1, Genome parent2) {
    Genome child = createGenome();

    if (rand() % 2) {
        child = parent1;
        mutateGenome(&parent1);
    } else {
        child = parent2;
        mutateGenome(&parent2);
    }

    if (rand() % 100 < MUTATION_RATE * 100) {
        mutateGenome(&child);
    }

    return child;
}

int main() {
    srand(time(NULL));

    Genome parent1 = createGenome();
    Genome parent2 = createGenome();
    Genome offspring;

    printf("Parent 1:\n");
    printGenome(parent1);
    printf("Parent 2:\n");
    printGenome(parent2);

    offspring = simulateEvolution(parent1, parent2);
    printf("Offspring:\n");
    printGenome(offspring);

    return 0;
}