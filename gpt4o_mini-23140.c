//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10

const char NUCLEOTIDES[] = {'A', 'T', 'C', 'G'};

// Function to generate a random DNA sequence
void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = NUCLEOTIDES[rand() % 4];
    }
    sequence[length] = '\0'; // Null terminate the string
}

// Function to mutate a DNA sequence
void mutate_sequence(char *sequence, int mutation_rate) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (rand() % 100 < mutation_rate) {
            int random_nucleotide = rand() % 4;
            sequence[i] = NUCLEOTIDES[random_nucleotide];
        }
    }
}

// Function to simulate the sequencing process
void simulate_sequencing(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1], int mutation_rate) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Original Sequence %d: %s\n", i + 1, sequences[i]);
        mutate_sequence(sequences[i], mutation_rate);
        printf("Mutated Sequence %d: %s\n\n", i + 1, sequences[i]);
    }
}

// Function to print all sequences
void print_sequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    // Prepare to hold DNA sequences
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];

    // Generate random DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_sequence(sequences[i], SEQUENCE_LENGTH);
    }

    // Print the initial sequences
    printf("Initial DNA Sequences:\n");
    print_sequences(sequences);
    printf("\n");

    // Simulate sequencing with 10% mutation rate
    simulate_sequencing(sequences, 10);

    return 0;
}