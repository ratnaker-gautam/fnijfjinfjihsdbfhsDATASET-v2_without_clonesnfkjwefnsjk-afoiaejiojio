//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SEQUENCE_LENGTH 50
#define NUM_MUTATIONS 5

// Function to generate a random DNA sequence
void generateRandomSequence(char *sequence, int length) {
    const char nucleotides[] = {'A', 'T', 'C', 'G'};
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null terminate the string
}

// Function to introduce random mutations into the DNA sequence
void introduceMutations(char *sequence, int length, int numMutations) {
    const char nucleotides[] = {'A', 'T', 'C', 'G'};
    for (int i = 0; i < numMutations; i++) {
        int position = rand() % length; // Random position to mutate
        char newNucleotide;
        do {
            newNucleotide = nucleotides[rand() % 4];
        } while (newNucleotide == sequence[position]); // Ensure it's a different nucleotide
        sequence[position] = newNucleotide; // Introduce mutation
    }
}

// Function to print a DNA sequence
void printSequence(const char *sequence) {
    printf("DNA Sequence: %s\n", sequence);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Allocate memory for the original and mutated sequences
    char originalSequence[SEQUENCE_LENGTH + 1];
    char mutatedSequence[SEQUENCE_LENGTH + 1];

    // Generate the original DNA sequence
    generateRandomSequence(originalSequence, SEQUENCE_LENGTH);
    strcpy(mutatedSequence, originalSequence); // Copy original to mutated

    // Introduce mutations to the mutated sequence
    introduceMutations(mutatedSequence, SEQUENCE_LENGTH, NUM_MUTATIONS);

    // Print the sequences
    printf("Original Sequence:\n");
    printSequence(originalSequence);
    printf("Mutated Sequence (with %d mutations):\n", NUM_MUTATIONS);
    printSequence(mutatedSequence);

    return 0;
}