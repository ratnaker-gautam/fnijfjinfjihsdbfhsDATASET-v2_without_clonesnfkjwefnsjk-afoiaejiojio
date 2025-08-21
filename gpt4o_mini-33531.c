//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 5
#define MAX_MUTATIONS 10
#define ALPHABET "ACGT"

// Function to generate a random DNA sequence
void generate_dna_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = ALPHABET[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to introduce mutations in a DNA sequence
void mutate_dna_sequence(char* sequence, int num_mutations) {
    int length = strlen(sequence);
    for (int i = 0; i < num_mutations; i++) {
        int position = rand() % length; // Random position to mutate
        char original_nucleotide = sequence[position];
        
        // Replace with a different nucleotide
        char new_nucleotide;
        do {
            new_nucleotide = ALPHABET[rand() % 4];
        } while (new_nucleotide == original_nucleotide);

        sequence[position] = new_nucleotide; // Apply mutation
    }
}

// Function to print DNA sequences
void print_sequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

// Function to analyze DNA sequences
void analyze_sequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int counts[4] = {0}; // A, C, G, T counts

        for (int j = 0; j < SEQUENCE_LENGTH; j++) {
            switch (sequences[i][j]) {
                case 'A': counts[0]++; break;
                case 'C': counts[1]++; break;
                case 'G': counts[2]++; break;
                case 'T': counts[3]++; break;
            }
        }
        printf("Analysis of Sequence %d:\n", i + 1);
        printf("A: %d, C: %d, G: %d, T: %d\n", counts[0], counts[1], counts[2], counts[3]);
    }
}

int main() {
    srand((unsigned int) time(NULL)); // Seed for randomness
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];

    // Generate initial DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_dna_sequence(sequences[i], SEQUENCE_LENGTH);
    }

    printf("Generated DNA Sequences:\n");
    print_sequences(sequences);

    // Mutate sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int mutations = rand() % (MAX_MUTATIONS + 1); // Random number of mutations
        mutate_dna_sequence(sequences[i], mutations);
    }

    printf("\nMutated DNA Sequences:\n");
    print_sequences(sequences);

    // Analyze the sequences
    printf("\nDNA Sequences Analysis:\n");
    analyze_sequences(sequences);

    return 0;
}