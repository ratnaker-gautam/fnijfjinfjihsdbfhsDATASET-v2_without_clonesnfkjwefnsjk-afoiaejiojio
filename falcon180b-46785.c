//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_MUTATION_RATE 0.05

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
} Genome;

void generate_random_genome(Genome* genome, float mutation_rate) {
    srand(time(NULL));
    for (int i = 0; i < MAX_SEQUENCE_LENGTH; i++) {
        genome->sequence[i] = rand() % 4; // A, C, G, or T
    }
    genome->length = MAX_SEQUENCE_LENGTH;

    // Introduce mutations
    for (int i = 0; i < genome->length; i++) {
        if (rand() % 100 < mutation_rate * 100) {
            genome->sequence[i] = rand() % 4;
        }
    }
}

void print_genome(Genome* genome) {
    for (int i = 0; i < genome->length; i++) {
        printf("%c", genome->sequence[i]);
    }
    printf("\n");
}

int main() {
    Genome genome1, genome2, offspring;

    // Generate random genomes for two parents
    generate_random_genome(&genome1, MAX_MUTATION_RATE);
    generate_random_genome(&genome2, MAX_MUTATION_RATE);

    // Crossover to create offspring
    int crossover_point = rand() % genome1.length;
    for (int i = 0; i <= crossover_point; i++) {
        offspring.sequence[i] = genome1.sequence[i];
    }
    for (int i = crossover_point; i < genome2.length; i++) {
        offspring.sequence[i] = genome2.sequence[i];
    }

    // Introduce additional mutations in offspring
    for (int i = 0; i < offspring.length; i++) {
        if (rand() % 100 < MAX_MUTATION_RATE * 100) {
            offspring.sequence[i] = rand() % 4;
        }
    }

    // Print genomes for parents and offspring
    printf("Parent 1:\n");
    print_genome(&genome1);
    printf("Parent 2:\n");
    print_genome(&genome2);
    printf("Offspring:\n");
    print_genome(&offspring);

    return 0;
}