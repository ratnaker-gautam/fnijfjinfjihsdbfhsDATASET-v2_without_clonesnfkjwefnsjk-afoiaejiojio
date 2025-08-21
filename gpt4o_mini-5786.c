//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1000
#define SEQUENCE_COUNT 5
#define MUTATION_RATE 0.05

const char* nucleotide = "ACGT";

// Function to generate a random DNA sequence of given length
void generate_random_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotide[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to mutate a sequence based on a specified mutation rate
void mutate_sequence(char* sequence, double mutation_rate) {
    int length = strlen(sequence);
    for (int i = 0; i < length; i++) {
        // Decide if the current nucleotide should mutate
        if ((double)rand() / RAND_MAX < mutation_rate) {
            char original = sequence[i];
            char mutated;
            // Select a different nucleotide
            do {
                mutated = nucleotide[rand() % 4];
            } while (mutated == original);
            sequence[i] = mutated; // Apply mutation
        }
    }
}

// Function to print the DNA sequences
void print_sequences(char sequences[SEQUENCE_COUNT][MAX_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

// Function to analyze and print the base composition of sequences
void analyze_sequences(char sequences[SEQUENCE_COUNT][MAX_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        int a_count = 0, c_count = 0, g_count = 0, t_count = 0;
        int length = strlen(sequences[i]);
        for (int j = 0; j < length; j++) {
            switch (sequences[i][j]) {
                case 'A':
                    a_count++;
                    break;
                case 'C':
                    c_count++;
                    break;
                case 'G':
                    g_count++;
                    break;
                case 'T':
                    t_count++;
                    break;
            }
        }
        printf("\nAnalysis of Sequence %d:\n", i + 1);
        printf("A: %d, C: %d, G: %d, T: %d\n", a_count, c_count, g_count, t_count);
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    char sequences[SEQUENCE_COUNT][MAX_LENGTH];

    // Generate and store sequences
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        generate_random_sequence(sequences[i], 50); // Generate 50 base long sequences
    }

    // Print original sequences
    printf("Original Sequences:\n");
    print_sequences(sequences, SEQUENCE_COUNT);

    // Mutate sequences
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        mutate_sequence(sequences[i], MUTATION_RATE);
    }

    // Print mutated sequences
    printf("\nMutated Sequences:\n");
    print_sequences(sequences, SEQUENCE_COUNT);

    // Analyze sequences
    analyze_sequences(sequences, SEQUENCE_COUNT);

    return 0;
}