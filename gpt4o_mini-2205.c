//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10
#define BASES "ACGT"

// Function to generate a random DNA sequence
void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = BASES[rand() % 4]; // Pick random base from A, C, G, T
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate mutations in a DNA sequence
void simulate_mutations(char *sequence, int mutation_rate) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (rand() % 100 < mutation_rate) {
            sequence[i] = BASES[rand() % 4]; // Mutate to a random base
        }
    }
}

// Function to print the DNA sequences
void print_sequences(char sequences[][SEQUENCE_LENGTH + 1], int count) {
    printf("\nGenerated DNA Sequences:\n");
    for (int i = 0; i < count; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

// Function to concatenate sequences for simulated assembly
void concatenate_sequences(char *assembled, char sequences[][SEQUENCE_LENGTH + 1], int count) {
    assembled[0] = '\0'; // Initialize as empty string
    for (int i = 0; i < count; i++) {
        strcat(assembled, sequences[i]);
    }
}

// Function to analyze mutations
void analyze_mutations(char *original, char *mutated) {
    int mutation_count = 0;
    printf("\nMutation Analysis:\n");
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (original[i] != mutated[i]) {
            printf("Mutation at position %d: %c -> %c\n", i + 1, original[i], mutated[i]);
            mutation_count++;
        }
    }
    printf("Total mutations: %d\n", mutation_count);
}

int main() {
    srand(time(NULL));

    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];
    char mutated_sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];
    char assembled_sequence[NUM_SEQUENCES * SEQUENCE_LENGTH + 1];

    // Generate random DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_sequence(sequences[i], SEQUENCE_LENGTH);
        strcpy(mutated_sequences[i], sequences[i]); // Copy original for mutation analysis
        simulate_mutations(mutated_sequences[i], 10); // 10% mutation rate
    }

    print_sequences(sequences, NUM_SEQUENCES);
    print_sequences(mutated_sequences, NUM_SEQUENCES);

    // Concatenate all sequences
    concatenate_sequences(assembled_sequence, sequences, NUM_SEQUENCES);
    printf("\nAssembled Sequence: %s\n", assembled_sequence);

    // Analyze mutations for the first sequence as an example
    analyze_mutations(sequences[0], mutated_sequences[0]);

    return 0;
}