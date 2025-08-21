//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define SEQUENCE_COUNT 10

// Function to generate a random nucleotide sequence
void generateRandomSequence(char *sequence, int length) {
    const char nucleotides[] = {'A', 'T', 'C', 'G'};
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate mutations in a sequence
void mutateSequence(char *sequence, float mutationRate) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if ((float)rand() / RAND_MAX < mutationRate) {
            const char nucleotides[] = {'A', 'T', 'C', 'G'};
            char original = sequence[i];
            char mutated;
            do {
                mutated = nucleotides[rand() % 4];
            } while (mutated == original);
            sequence[i] = mutated;
        }
    }
}

// Function to print statistics of sequences
void printStatistics(char sequences[SEQUENCE_COUNT][SEQUENCE_LENGTH + 1]) {
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        int aCount = 0, tCount = 0, cCount = 0, gCount = 0;

        for (int j = 0; j < SEQUENCE_LENGTH; j++) {
            switch (sequences[i][j]) {
                case 'A': aCount++; break;
                case 'T': tCount++; break;
                case 'C': cCount++; break;
                case 'G': gCount++; break;
            }
        }

        printf("Sequence %d:\n", i + 1);
        printf("A: %d, T: %d, C: %d, G: %d\n", aCount, tCount, cCount, gCount);
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    char sequences[SEQUENCE_COUNT][SEQUENCE_LENGTH + 1]; // 2D array for the sequences

    // Generate random sequences
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        generateRandomSequence(sequences[i], SEQUENCE_LENGTH);
    }

    // Print original sequences
    printf("Original Sequences:\n");
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
    printf("\n");

    // Mutate sequences with a specified mutation rate
    float mutationRate = 0.1; // 10% mutation rate
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        mutateSequence(sequences[i], mutationRate);
    }

    // Print mutated sequences
    printf("Mutated Sequences:\n");
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
    printf("\n");

    // Print statistics about the sequences
    printStatistics(sequences);

    return 0;
}