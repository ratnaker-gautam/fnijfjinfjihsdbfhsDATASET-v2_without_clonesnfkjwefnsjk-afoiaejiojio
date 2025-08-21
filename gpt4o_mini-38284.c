//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10

const char nucleotides[] = {'A', 'C', 'G', 'T'};

// Function prototypes
void generate_sequence(char *sequence, int length);
void simulate_genome_sequencing(int num_sequences);
void print_sequence(const char *sequence);

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate genome sequencing for specified number of sequences
    printf("Simulating genome sequencing...\n");
    simulate_genome_sequencing(NUM_SEQUENCES);

    return 0;
}

// Function to generate a random DNA sequence of given length
void generate_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4]; // Randomly pick a nucleotide
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate genome sequencing by generating multiple sequences
void simulate_genome_sequencing(int num_sequences) {
    char sequence[SEQUENCE_LENGTH + 1];

    for (int i = 0; i < num_sequences; i++) {
        generate_sequence(sequence, SEQUENCE_LENGTH);
        printf("Sequence %d: ", i + 1);
        print_sequence(sequence);
    }
}

// Function to print a DNA sequence
void print_sequence(const char *sequence) {
    printf("%s\n", sequence);
}

// Function to introduce mutations into a sequence randomly
void introduce_mutations(char *sequence, int mutations) {
    int seq_len = strlen(sequence);
    for (int i = 0; i < mutations; i++) {
        int pos = rand() % seq_len; // Choose a random position
        sequence[pos] = nucleotides[rand() % 4]; // Mutate to a new nucleotide
    }
}

// Function to replicate sequences with potential mutations
void replicate_sequences_with_mutations(char *original, int mutations) {
    char mutated_sequence[SEQUENCE_LENGTH + 1];
    strcpy(mutated_sequence, original); // Copy original sequence
    introduce_mutations(mutated_sequence, mutations); // Mutate the sequence
    printf("Mutated Sequence: ");
    print_sequence(mutated_sequence);
}