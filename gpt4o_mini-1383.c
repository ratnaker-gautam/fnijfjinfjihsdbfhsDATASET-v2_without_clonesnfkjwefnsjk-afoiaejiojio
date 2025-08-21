//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DNA_LENGTH 100
#define SEQUENCE_COUNT 10
#define MAX_MUTATIONS 5

// Define the DNA sequence structure
typedef struct {
    char sequence[DNA_LENGTH + 1]; // +1 for null terminator
    int mutation_count;
} DNA;

// Function to generate a random DNA sequence
void generate_dna_sequence(DNA *dna) {
    const char *nucleotides = "ACGT";
    for (int i = 0; i < DNA_LENGTH; i++) {
        dna->sequence[i] = nucleotides[rand() % 4]; // Random selection of A, C, G, T
    }
    dna->sequence[DNA_LENGTH] = '\0'; // Null-terminate the string
    dna->mutation_count = 0; // Initialize mutation count
}

// Function to perform mutations on a DNA sequence
void mutate_dna(DNA *dna) {
    for (int i = 0; i < MAX_MUTATIONS; i++) {
        int position = rand() % DNA_LENGTH; // Random position to mutate
        char original_nucleotide = dna->sequence[position];
        char new_nucleotide;

        // Ensure new nucleotide is different
        do {
            new_nucleotide = "ACGT"[rand() % 4];
        } while (new_nucleotide == original_nucleotide);

        dna->sequence[position] = new_nucleotide; // Apply mutation
        dna->mutation_count++;
    }
}

// Function to print the DNA sequence
void print_dna(const DNA *dna, int index) {
    printf("Sequence %d: %s (Mutations: %d)\n", index + 1, dna->sequence, dna->mutation_count);
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    DNA sequences[SEQUENCE_COUNT];

    // Generate initial DNA sequences
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        generate_dna_sequence(&sequences[i]);
    }

    // Print original sequences
    printf("Original DNA Sequences:\n");
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        print_dna(&sequences[i], i);
    }

    // Mutate the DNA sequences
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        mutate_dna(&sequences[i]);
    }

    // Print mutated sequences
    printf("\nMutated DNA Sequences:\n");
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        print_dna(&sequences[i], i);
    }

    // Free up any resources if necessary (not needed in this case)

    return 0;
}