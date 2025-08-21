//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 100
#define ALPHABET "ACGT"

// Function to generate a random DNA sequence of given length
void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = ALPHABET[rand() % 4]; // Randomly choose A, C, G, or T
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate the sequencing of DNA sequences
void simulate_sequencing(int num_sequences, int sequence_length) {
    FILE *fp = fopen("simulated_sequences.txt", "w");
    if (fp == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char sequence[MAX_SEQUENCE_LENGTH + 1];
    for (int i = 0; i < num_sequences; i++) {
        generate_random_sequence(sequence, sequence_length);
        fprintf(fp, ">Sequence_%d\n%s\n", i + 1, sequence);
    }
    fclose(fp);
}

// Function to simulate mutation on a DNA sequence
void mutate_sequence(char *sequence, int num_mutations) {
    int length = strlen(sequence);
    for (int i = 0; i < num_mutations; i++) {
        int position = rand() % length;
        char old_base = sequence[position];
        char new_base;
        // Generate a new base that is different from the old one
        do {
            new_base = ALPHABET[rand() % 4];
        } while (new_base == old_base);
        sequence[position] = new_base; // Replace old base with new base
    }
}

// Function to read sequences from a file
void read_sequences(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        if (line[0] == '>') {
            printf("%s", line); // Print sequence header
        } else {
            printf("%s", line); // Print sequence
        }
    }
    fclose(fp);
}

// Main function
int main() {
    srand(time(NULL)); // Seed for randomness
    int sequence_length = 50;  // Length of individual sequences

    printf("Simulating DNA sequencing...\n");
    simulate_sequencing(NUM_SEQUENCES, sequence_length);
    printf("Simulated %d DNA sequences of length %d.\n", NUM_SEQUENCES, sequence_length);
    
    // Read and display simulated sequences
    printf("Reading simulated sequences from file:\n");
    read_sequences("simulated_sequences.txt");

    // Mutation simulation
    printf("Mutating sequences...\n");
    char mutated_sequence[MAX_SEQUENCE_LENGTH + 1];
    generate_random_sequence(mutated_sequence, sequence_length);
    printf("Original Sequence: %s\n", mutated_sequence);
    
    mutate_sequence(mutated_sequence, 5); // Mutate 5 times
    printf("Mutated Sequence: %s\n", mutated_sequence);

    return 0;
}