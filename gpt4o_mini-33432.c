//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 10

const char nucleotides[] = {'A', 'T', 'C', 'G'};

// Function to generate a random DNA sequence
void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0';  // Null-terminate the string
}

// Function to simulate sequencing error
char introduce_mutation(char nucleotide) {
    int mutation_type = rand() % 3;
    // Randomly mutate the nucleotide to one of the other three
    if (mutation_type == 0) {
        return nucleotides[(rand() % 3 + (strchr(nucleotides, nucleotide) - nucleotides + 1)) % 4];
    } else if (mutation_type == 1) {
        return nucleotide; // No mutation
    } else {
        return nucleotide; // Insertion or deletion logic can be added
    }
}

// Function to simulate genome sequencing with errors
void simulate_sequencing(char *original_sequence, char *produced_sequence, int length) {
    for (int i = 0; i < length; i++) {
        produced_sequence[i] = introduce_mutation(original_sequence[i]);
    }
    produced_sequence[length] = '\0';  // Null-terminate the string
}

// Function to print the sequences
void print_sequences(const char *original, const char *produced, int index) {
    printf("Original Sequence %d: %s\n", index + 1, original);
    printf("Produced Sequence %d (Sequencing with errors): %s\n", index + 1, produced);
}

int main() {
    srand(time(NULL));  // Seed random number generator
    char original_sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH + 1];
    char produced_sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH + 1];

    // Generate random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int length = rand() % (MAX_SEQUENCE_LENGTH - 1) + 1; // Length between 1 and MAX_SEQUENCE_LENGTH
        generate_random_sequence(original_sequences[i], length);
    }

    // Simulate sequencing
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        simulate_sequencing(original_sequences[i], produced_sequences[i], strlen(original_sequences[i]));
    }

    // Print original and produced sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        print_sequences(original_sequences[i], produced_sequences[i], i);
    }

    return 0;
}