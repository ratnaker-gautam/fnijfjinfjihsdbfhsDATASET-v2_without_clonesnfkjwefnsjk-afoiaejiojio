//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQ_LENGTH 1000
#define NUM_SEQUENCES 10
#define MUTATION_RATE 0.05

typedef struct {
    char sequence[MAX_SEQ_LENGTH];
} Genome;

void initialize_genome(Genome *genome, int length) {
    const char bases[] = "ACGT";
    for (int i = 0; i < length; i++) {
        genome->sequence[i] = bases[rand() % 4];
    }
    genome->sequence[length] = '\0'; // Null-terminate the string
}

void print_genome(const Genome *genome) {
    printf("Genome: %s\n", genome->sequence);
}

void mutate_genome(Genome *genome, float mutation_rate) {
    int length = strlen(genome->sequence);
    for (int i = 0; i < length; i++) {
        if ((float)rand() / RAND_MAX < mutation_rate) {
            const char bases[] = "ACGT";
            genome->sequence[i] = bases[rand() % 4]; // Replace with a random base
        }
    }
}

void crossover_genomes(const Genome *parent1, const Genome *parent2, Genome *child) {
    int length = strlen(parent1->sequence);
    int crossover_point = rand() % length;

    // Perform crossover
    for (int i = 0; i < length; i++) {
        if (i < crossover_point) {
            child->sequence[i] = parent1->sequence[i];
        } else {
            child->sequence[i] = parent2->sequence[i];
        }
    }
    child->sequence[length] = '\0'; // Null-terminate the string
}

int main() {
    srand(time(NULL)); // Seed for randomness

    Genome genomes[NUM_SEQUENCES];
    int genome_length = 50; // Define genome length

    // Initialize genomes with random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        initialize_genome(&genomes[i], genome_length);
        print_genome(&genomes[i]);
    }

    // Simulate mutations
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Mutating genome %d...\n", i);
        mutate_genome(&genomes[i], MUTATION_RATE);
        print_genome(&genomes[i]);
    }

    // Simulate crossover between pairs
    Genome child;
    crossover_genomes(&genomes[0], &genomes[1], &child);
    printf("Crossover result (Child Genome):\n");
    print_genome(&child);

    return 0;
}