//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUM_GENOMES 5
#define BASES "ACGT"
#define MUTATION_PROBABILITY 0.1

// Function to generate a random nucleotide sequence
void generate_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = BASES[rand() % 4]; // Randomly select A, C, G, or T
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to mutate the sequence based on a mutation probability
void mutate_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        if (((double) rand() / RAND_MAX) < MUTATION_PROBABILITY) {
            // Introduce a mutation
            char new_base;
            do {
                new_base = BASES[rand() % 4]; // Randomly select a new base
            } while (new_base == sequence[i]); // Ensure it's a different base
            sequence[i] = new_base; // Mutate the allele
        }
    }
}

// Function to print the genomes in a paranoid fashion
void print_genomes(char genomes[NUM_GENOMES][SEQUENCE_LENGTH + 1]) {
    printf("Generated Genomes:\n");
    for (int i = 0; i < NUM_GENOMES; i++) {
        printf("Genome %d: %s\n", i + 1, genomes[i]);
        printf("Analysis: Is this genome suspicious? ");
        
        // Let's be paranoid: Check for any suspicious patterns
        if (strstr(genomes[i], "AAAA") || strstr(genomes[i], "TTTT") ||
            strstr(genomes[i], "CCCC") || strstr(genomes[i], "GGGG")) {
            printf("Yes, there's a suspicious repetition!\n");
        } else {
            printf("No, seems safe for now...\n");
        }
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    char genomes[NUM_GENOMES][SEQUENCE_LENGTH + 1];

    for (int i = 0; i < NUM_GENOMES; i++) {
        generate_sequence(genomes[i], SEQUENCE_LENGTH);
        printf("Genome %d generated: %s\n", i + 1, genomes[i]);
        mutate_sequence(genomes[i], SEQUENCE_LENGTH);
    }

    print_genomes(genomes);

    // Additional paranoia checks
    printf("Final paranoia check: Are we done? ");
    if (rand() % 2 == 0) {
        printf("Definitely not...\n");
    } else {
        printf("Maybe... but check again just in case.\n");
    }

    return 0;
}