//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQ_LENGTH 1000
#define NUM_GENOMES 10
#define BASES "ACGT"

typedef struct {
    char name[50];
    char sequence[MAX_SEQ_LENGTH];
    int length;
} Genome;

void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = BASES[rand() % 4];
    }
    sequence[length] = '\0'; // null-terminate the string
}

void print_genome(const Genome *genome) {
    printf("Genome Name: %s\n", genome->name);
    printf("Sequence: %s\n", genome->sequence);
    printf("Length: %d\n\n", genome->length);
}

void mutate_genome(Genome *genome, float mutation_rate) {
    for (int i = 0; i < genome->length; i++) {
        if ((rand() / (float)RAND_MAX) < mutation_rate) {
            genome->sequence[i] = BASES[rand() % 4]; // Replace with a random base
        }
    }
}

void simulate_genome_sequencing(Genome *genome) {
    printf("Simulating sequencing of genome: %s\n", genome->name);
    for (int i = 0; i < genome->length; i += 10) {
        printf("Sequencing position %d: ", i);
        for (int j = 0; j < 10 && (i + j) < genome->length; j++) {
            printf("%c", genome->sequence[i + j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Genome genomes[NUM_GENOMES];
    int lengths[NUM_GENOMES] = {100, 150, 200, 250, 300, 350, 400, 450, 500, 550};

    // Generate random genomes
    for (int i = 0; i < NUM_GENOMES; i++) {
        snprintf(genomes[i].name, sizeof(genomes[i].name), "Genome_%d", i + 1);
        genomes[i].length = lengths[i];
        generate_random_sequence(genomes[i].sequence, genomes[i].length);
    }

    // Print original genomes
    printf("Original Genomes:\n");
    for (int i = 0; i < NUM_GENOMES; i++) {
        print_genome(&genomes[i]);
    }

    // Mutate genomes with a defined mutation rate
    float mutation_rate = 0.05; // 5%
    for (int i = 0; i < NUM_GENOMES; i++) {
        mutate_genome(&genomes[i], mutation_rate);
    }

    // Print mutated genomes
    printf("Mutated Genomes:\n");
    for (int i = 0; i < NUM_GENOMES; i++) {
        print_genome(&genomes[i]);
    }

    // Simulate genome sequencing
    for (int i = 0; i < NUM_GENOMES; i++) {
        simulate_genome_sequencing(&genomes[i]);
    }
    
    return 0;
}