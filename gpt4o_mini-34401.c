//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define SEQUENCE_COUNT 100

// Function to generate a random DNA sequence of given length
void generate_random_dna(char* sequence, int length) {
    const char nucleotides[] = {'A', 'T', 'C', 'G'};
    for (int i = 0; i < length; ++i) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0';
}

// Function to simulate mutation in a DNA sequence
void mutate_sequence(char* sequence, int mutation_rate) {
    int length = strlen(sequence);
    for (int i = 0; i < length; ++i) {
        if (rand() % 100 < mutation_rate) { // Mutation occurs at given mutation_rate%
            char new_nucleotide;
            do {
                new_nucleotide = "ATCG"[rand() % 4];
            } while (new_nucleotide == sequence[i]); // Ensure new nucleotide is different

            sequence[i] = new_nucleotide; // Apply mutation
        }
    }
}

// Function to perform a simple analysis of the DNA sequence
void analyze_sequence(const char* sequence) {
    int count[4] = {0}; // A, T, C, G

    for (int i = 0; i < strlen(sequence); ++i) {
        switch (sequence[i]) {
            case 'A': count[0]++; break;
            case 'T': count[1]++; break;
            case 'C': count[2]++; break;
            case 'G': count[3]++; break;
        }
    }

    printf("Analysis of the sequence:\n");
    printf("A: %d, T: %d, C: %d, G: %d\n", count[0], count[1], count[2], count[3]);
}

// Function to print all generated sequences
void print_sequences(char sequences[SEQUENCE_COUNT][MAX_GENOME_LENGTH + 1]) {
    printf("Generated DNA Sequences:\n");
    for (int i = 0; i < SEQUENCE_COUNT; ++i) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char sequences[SEQUENCE_COUNT][MAX_GENOME_LENGTH + 1];
    int sequence_length = 100;
    int mutation_rate = 5; // Mutation chance in percentage

    // Step 1: Generate random DNA sequences
    for (int i = 0; i < SEQUENCE_COUNT; ++i) {
        generate_random_dna(sequences[i], sequence_length);
    }

    // Step 2: Mutate the generated sequences
    for (int i = 0; i < SEQUENCE_COUNT; ++i) {
        mutate_sequence(sequences[i], mutation_rate);
    }

    // Step 3: Print generated sequences
    print_sequences(sequences);

    // Step 4: Analyze each mutated sequence
    for (int i = 0; i < SEQUENCE_COUNT; ++i) {
        printf("\nAnalyzing Sequence %d after mutation:\n", i + 1);
        analyze_sequence(sequences[i]);
    }

    return 0;
}