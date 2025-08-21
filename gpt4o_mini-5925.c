//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Constants for the simulation
#define MAX_SEQUENCE_LENGTH 1000
#define NUCLEOTIDES "ACGT"
#define NUM_SEQUENCES 5

// Function declarations
void generateRandomSequence(char *sequence, int length);
void mutateSequence(char *sequence, int mutationRate);
void printSequences(char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH]);

// Entry function
int main() {
    srand(time(NULL)); // Seed randomness
    char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH];

    // Generate random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generateRandomSequence(sequences[i], MAX_SEQUENCE_LENGTH);
    }

    printf("Original Sequences:\n");
    printSequences(sequences);

    // Mutate the sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        mutateSequence(sequences[i], 10); // 10% mutation rate
    }

    printf("\nMutated Sequences:\n");
    printSequences(sequences);

    return 0;
}

// Function to generate a random DNA sequence
void generateRandomSequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = NUCLEOTIDES[rand() % 4]; // Pick a random nucleotide
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to mutate a specified sequence 
void mutateSequence(char *sequence, int mutationRate) {
    int len = strlen(sequence);
    for (int i = 0; i < len; i++) {
        if (rand() % 100 < mutationRate) { // Apply mutation based on mutation rate
            // Choose a new nucleotide
            char newNucleotide;
            do {
                newNucleotide = NUCLEOTIDES[rand() % 4];
            } while (newNucleotide == sequence[i]); // Ensure it's a different nucleotide
            
            sequence[i] = newNucleotide; // Mutate the sequence
        }
    }
}

// Function to print DNA sequences
void printSequences(char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH]) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}