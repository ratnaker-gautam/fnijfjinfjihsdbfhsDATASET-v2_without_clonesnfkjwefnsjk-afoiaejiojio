//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DNA_SEQUENCE_LENGTH 100 // Length of DNA sequence
#define SEQUENCE_COUNT 10        // Number of sequences to simulate
#define MUTATION_RATE 0.1        // Probability of mutation

// Function prototypes
void generate_random_dna(char *sequence, int length);
void mutate_sequence(char *sequence, float mutation_rate);
void print_sequence(const char *sequence, int index);
void save_sequences_to_file(const char *filename, char sequences[SEQUENCE_COUNT][DNA_SEQUENCE_LENGTH]);

int main() {
    srand(time(NULL)); // Seed for random number generation

    char sequences[SEQUENCE_COUNT][DNA_SEQUENCE_LENGTH];

    // Generate random DNA sequences
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        generate_random_dna(sequences[i], DNA_SEQUENCE_LENGTH);
    }

    // Mutate sequences
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        mutate_sequence(sequences[i], MUTATION_RATE);
    }

    // Print sequences
    printf("Generated DNA Sequences:\n");
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        print_sequence(sequences[i], i);
    }

    // Save sequences to file
    save_sequences_to_file("dna_sequences.txt", sequences);

    printf("Sequences saved to dna_sequences.txt\n");
    return 0;
}

// Function to generate a random DNA sequence
void generate_random_dna(char *sequence, int length) {
    const char bases[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = bases[rand() % 4]; // Randomly select from A, C, G, T
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to mutate a DNA sequence
void mutate_sequence(char *sequence, float mutation_rate) {
    for (int i = 0; i < DNA_SEQUENCE_LENGTH; i++) {
        if ((float)rand() / RAND_MAX < mutation_rate) {
            const char bases[] = "ACGT";
            char original_base = sequence[i];
            // Get a new base that is not the same as the original
            char new_base;
            do {
                new_base = bases[rand() % 4];
            } while (new_base == original_base);
            sequence[i] = new_base; // Mutate the base
        }
    }
}

// Function to print a DNA sequence with an index
void print_sequence(const char *sequence, int index) {
    printf("Sequence %d: %s\n", index + 1, sequence);
}

// Function to save the generated sequences to a file
void save_sequences_to_file(const char *filename, char sequences[SEQUENCE_COUNT][DNA_SEQUENCE_LENGTH]) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        fprintf(file, "Sequence %d: %s\n", i + 1, sequences[i]);
    }
    fclose(file);
}