//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define MUTATION_RATE 0.05 // 5% mutation rate
#define NUCLEOBASES "ACGT"

// Function declarations
void generateRandomSequence(char *sequence, int length);
void introduceMutations(char *sequence, int length);
void analyzeSequence(const char *sequence, int length);
void printResults(int counts[4]);

int main() {
    char dnaSequence[SEQUENCE_LENGTH + 1]; // Extra space for null-terminator
    srand((unsigned int)time(NULL)); // Seed for random generation

    // Step 1: Generate random DNA sequence
    generateRandomSequence(dnaSequence, SEQUENCE_LENGTH);
    printf("Generated DNA Sequence: %s\n", dnaSequence);

    // Step 2: Introduce random mutations
    introduceMutations(dnaSequence, SEQUENCE_LENGTH);
    printf("Sequence After Mutations: %s\n", dnaSequence);

    // Step 3: Analyze the modified sequence
    analyzeSequence(dnaSequence, SEQUENCE_LENGTH);

    return 0;
}

// Function to generate a random DNA sequence
void generateRandomSequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = NUCLEOBASES[rand() % 4]; // Randomly select A, C, G, or T
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to introduce mutations in the DNA sequence
void introduceMutations(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        if ((double)rand() / RAND_MAX < MUTATION_RATE) { // Check if mutation occurs
            char originalBase = sequence[i];
            char newBase;
            do {
                newBase = NUCLEOBASES[rand() % 4]; // Choose a new base different from the original
            } while (newBase == originalBase);
            sequence[i] = newBase; // Introduce mutation
        }
    }
}

// Function to analyze the frequency of each nucleobase
void analyzeSequence(const char *sequence, int length) {
    int counts[4] = {0}; // Array to hold counts of A, C, G, T

    for (int i = 0; i < length; i++) {
        switch (sequence[i]) {
            case 'A': counts[0]++; break;
            case 'C': counts[1]++; break;
            case 'G': counts[2]++; break;
            case 'T': counts[3]++; break;
        }
    }

    printResults(counts);
}

// Function to print nucleotide counts
void printResults(int counts[4]) {
    printf("Nucleotide Frequencies:\n");
    printf("A: %d\n", counts[0]);
    printf("C: %d\n", counts[1]);
    printf("G: %d\n", counts[2]);
    printf("T: %d\n", counts[3]);
    printf("Total bases analyzed: %d\n", counts[0] + counts[1] + counts[2] + counts[3]);
}