//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 10

// Function to generate a random DNA sequence
void generateRandomDNA(char *sequence, int length) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0';
}

// Function to mutate a DNA sequence
void mutateDNA(char *sequence, int mutationRate) {
    int length = strlen(sequence);
    for (int i = 0; i < length; i++) {
        if (rand() % 100 < mutationRate) {
            char originalNucleotide = sequence[i];
            char newNucleotide;
            do {
                newNucleotide = "ACGT"[rand() % 4];
            } while (newNucleotide == originalNucleotide);
            sequence[i] = newNucleotide; // Replace the original nucleotide
        }
    }
}

// Function to print the DNA sequences
void printSequences(char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH]) {
    printf("Generated DNA Sequences:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

int main() {
    srand(time(NULL)); // Initialize random seed
    char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH];

    printf("Shocking DNA Sequence Simulator!\n");
    printf("-----------------------------------\n");

    // Generate random DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int length = rand() % (MAX_SEQUENCE_LENGTH / 2) + 1; // Sequence length 1 to 500
        generateRandomDNA(sequences[i], length);
        printf("Generated Sequence %d of length %d: %s\n", i + 1, length, sequences[i]);
    }

    // Mutate the sequences with a shocking rate
    int mutationRate = 20; // 20% mutation
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("\nMutating Sequence %d...\n", i + 1);
        printf("Original Sequence: %s\n", sequences[i]);
        mutateDNA(sequences[i], mutationRate);
        printf("Mutated Sequence: %s\n", sequences[i]);
    }

    // Print all sequences again
    printSequences(sequences);

    printf("-----------------------------------\n");
    printf("Simulation completed! Shocking results!\n");

    return 0;
}