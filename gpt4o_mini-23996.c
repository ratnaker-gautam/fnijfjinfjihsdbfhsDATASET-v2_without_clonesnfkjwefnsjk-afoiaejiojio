//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10

// Function to generate a random DNA sequence
void generate_dna_sequence(char *sequence, int length) {
    const char nucleotides[] = "ACGT"; // The four nucleotides
    for (int i = 0; i < length; i++) {
        int random_index = rand() % 4; // Random index between 0 and 3
        sequence[i] = nucleotides[random_index]; // Assign a nucleotide
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to write sequences to a file
void write_sequences_to_file(const char *filename, char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH + 1]) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        fprintf(file, ">Sequence_%d\n", i + 1); // Header for each sequence
        fprintf(file, "%s\n", sequences[i]); // Write the sequence
    }

    fclose(file);
}

// Function to read sequences from a file and display them
void read_sequences_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char line[128];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line); // Print each line read from the file
    }

    fclose(file);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH + 1]; // Array to hold sequences

    // Generate random DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_dna_sequence(sequences[i], MAX_SEQUENCE_LENGTH);
    }

    // Write generated sequences to a file
    const char *filename = "dna_sequences.txt";
    write_sequences_to_file(filename, sequences);

    // Read and display the sequences from the file
    printf("Generated DNA sequences saved to '%s':\n\n", filename);
    read_sequences_from_file(filename);

    return 0; // Successful termination
}