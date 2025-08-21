//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define constants
#define MAX_GENOME_LENGTH 1000
#define MAX_MUTATIONS 100
#define GENOME_COUNT 5

// Function to generate a random nucleotide sequence
void generate_sequence(char *sequence, int length) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0';  // Null-terminate the string
}

// Function to introduce mutations into a genome sequence
void mutate_sequence(char *sequence, float mutation_rate) {
    int length = strlen(sequence);
    for (int i = 0; i < length; i++) {
        if ((float)rand() / RAND_MAX < mutation_rate) {
            char original_nucleotide = sequence[i];
            char new_nucleotide;
            do {
                new_nucleotide = "ACGT"[rand() % 4]; // Random new nucleotide
            } while (new_nucleotide == original_nucleotide); // Prevent no mutation
            sequence[i] = new_nucleotide;
        }
    }
}

// Function to print sequences and mutations
void print_sequences(const char sequences[][MAX_GENOME_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

// Function to compare original and mutated sequences
void compare_sequences(const char *original, const char *mutated) {
    int length = strlen(original);
    int differences = 0;

    for (int i = 0; i < length; i++) {
        if (original[i] != mutated[i]) {
            differences++;
        }
    }

    printf("Differences: %d out of %d\n", differences, length);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Array to hold original genome sequences
    char genomes[GENOME_COUNT][MAX_GENOME_LENGTH];

    // Generate random genome sequences
    for (int i = 0; i < GENOME_COUNT; i++) {
        generate_sequence(genomes[i], MAX_GENOME_LENGTH - 1); // Leave space for null-terminator
    }

    // Create a copy of the genomes for mutation
    char mutated_genomes[GENOME_COUNT][MAX_GENOME_LENGTH];
    float mutation_rate = 0.05; // 5% mutation rate

    // Introduce mutations and compare
    for (int i = 0; i < GENOME_COUNT; i++) {
        strcpy(mutated_genomes[i], genomes[i]); // Copy original to mutated
        mutate_sequence(mutated_genomes[i], mutation_rate); // Mutate the sequence
    }

    // Print original and mutated sequences side by side
    printf("\nOriginal Sequences and Mutated Sequences:\n");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < GENOME_COUNT; i++) {
        printf("Original: %s\nMutated:  %s\n", genomes[i], mutated_genomes[i]);
        compare_sequences(genomes[i], mutated_genomes[i]); // Compare the sequences
        printf("-----------------------------------------------------\n");
    }

    return 0;
}