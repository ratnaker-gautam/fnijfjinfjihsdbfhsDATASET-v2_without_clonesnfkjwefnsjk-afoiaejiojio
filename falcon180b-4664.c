//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the DNA nucleotides
#define A 0
#define C 1
#define G 2
#define T 3

// Define the length of the genome
#define GENOME_LENGTH 1000000

// Define the mutation rate
#define MUTATION_RATE 0.001

// Define the number of generations
#define NUM_GENERATIONS 1000

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the genome
    int genome[GENOME_LENGTH];
    for (int i = 0; i < GENOME_LENGTH; i++) {
        genome[i] = rand() % 4;
    }

    // Print the initial genome
    printf("Initial genome:\n");
    for (int i = 0; i < GENOME_LENGTH; i++) {
        switch (genome[i]) {
            case A:
                printf("A");
                break;
            case C:
                printf("C");
                break;
            case G:
                printf("G");
                break;
            case T:
                printf("T");
                break;
        }
    }
    printf("\n");

    // Simulate evolution
    for (int generation = 0; generation < NUM_GENERATIONS; generation++) {
        // Print the current generation
        printf("Generation %d:\n", generation);

        // Simulate mutations
        for (int i = 0; i < GENOME_LENGTH; i++) {
            if (rand() % 100 < MUTATION_RATE * 100) {
                int newNucleotide = rand() % 4;
                genome[i] = newNucleotide;
            }
        }

        // Print the current genome
        for (int i = 0; i < GENOME_LENGTH; i++) {
            switch (genome[i]) {
                case A:
                    printf("A");
                    break;
                case C:
                    printf("C");
                    break;
                case G:
                    printf("G");
                    break;
                case T:
                    printf("T");
                    break;
            }
        }
        printf("\n");
    }

    return 0;
}