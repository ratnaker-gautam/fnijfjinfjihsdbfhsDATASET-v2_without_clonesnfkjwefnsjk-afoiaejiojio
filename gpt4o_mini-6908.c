//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQ_LENGTH 1000  // Maximum length of sequence
#define NUM_SEQUENCES 50      // Number of sequences to generate
#define BASES "ACGT"          // Possible bases in a DNA sequence

// Function to generate a random DNA sequence of given length
void generate_random_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = BASES[rand() % 4]; // Randomly select A, C, G, or T
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate genome sequencing by introducing random mutations
void simulate_sequencing_with_mutations(const char* original, char* sequenced, float mutation_rate) {
    for (int i = 0; i < strlen(original); i++) {
        if ((float)rand() / RAND_MAX < mutation_rate) { // Introduce mutation based on mutation rate
            sequenced[i] = BASES[rand() % 4]; // Replace with a random base
        } else {
            sequenced[i] = original[i]; // Keep original base
        }
    }
    sequenced[strlen(original)] = '\0'; // Null-terminate the string
}

// Function to print the sequences in a readable format
void print_sequences(const char sequences[][MAX_SEQ_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    char original_sequences[NUM_SEQUENCES][MAX_SEQ_LENGTH];
    char mutated_sequences[NUM_SEQUENCES][MAX_SEQ_LENGTH];

    // Generate random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int length = rand() % (MAX_SEQ_LENGTH - 1) + 1; // Random length between 1 and MAX_SEQ_LENGTH
        generate_random_sequence(original_sequences[i], length);
    }

    // Introduce mutations to the original sequences
    float mutation_rate = 0.05; // 5% mutation rate
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        simulate_sequencing_with_mutations(original_sequences[i], mutated_sequences[i], mutation_rate);
    }

    // Print original and mutated sequences
    printf("\nOriginal Sequences:\n");
    print_sequences(original_sequences, NUM_SEQUENCES);

    printf("\nMutated Sequences:\n");
    print_sequences(mutated_sequences, NUM_SEQUENCES);

    return 0;
}