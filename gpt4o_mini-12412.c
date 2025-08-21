//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10
#define NUM_BASES 4

const char bases[NUM_BASES] = {'A', 'C', 'G', 'T'};

// Function to generate a random DNA sequence
void generateRandomDNASequence(char* sequence) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        sequence[i] = bases[rand() % NUM_BASES]; // Pick a random base
    }
    sequence[SEQUENCE_LENGTH] = '\0'; // Null-terminate the string
}

// Function to perform a simple similarity check (Hamming distance)
int calculateHammingDistance(const char* seq1, const char* seq2) {
    int distance = 0;
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (seq1[i] != seq2[i]) {
            distance++;
        }
    }
    return distance;
}

// Function to simulate sequencing reads
void simulateSequencingReads(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    // Print header
    printf("=== Genome Sequencing Simulator ===\n");
    printf("Generated %d Random DNA Sequences:\n", NUM_SEQUENCES);

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generateRandomDNASequence(sequences[i]);
        printf("Sequence %2d: %s\n", i + 1, sequences[i]);
    }
}

// Function to compare generated sequences
void compareSequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    printf("\n=== Comparing Sequences ===\n");

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        for (int j = i + 1; j < NUM_SEQUENCES; j++) {
            int distance = calculateHammingDistance(sequences[i], sequences[j]);
            printf("Hamming distance between Sequence %2d and Sequence %2d: %d\n", i + 1, j + 1, distance);
        }
    }
}

// Function to print sequences
void printSequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    printf("\n=== All Generated Sequences ===\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %2d: %s\n", i + 1, sequences[i]);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Array to hold the DNA sequences
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];

    // Simulate the sequencing
    simulateSequencingReads(sequences);

    // Compare the generated sequences
    compareSequences(sequences);

    // Print all sequences
    printSequences(sequences);

    printf("\n=== Simulation Complete! ===\n");

    return 0;
}