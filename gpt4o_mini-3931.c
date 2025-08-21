//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DNA_LENGTH 1000
#define SEQUENCE_COUNT 10
#define MAX_MISMATCHES 5

const char *nucleotides = "ACGT";

void generate_random_dna(char* dna, int length) {
    for (int i = 0; i < length; i++) {
        dna[i] = nucleotides[rand() % 4];
    }
    dna[length] = '\0';  // Null terminate the string
}

void simulate_mismatches(const char* original, char* sequence, int max_mismatches) {
    int length = strlen(original);
    int mismatches = rand() % (max_mismatches + 1);  // Random number of mismatches

    strcpy(sequence, original);  // Start with the original sequence

    for (int i = 0; i < mismatches; i++) {
        int position = rand() % length;  // Random position to change
        char new_nucleotide;
        do {
            new_nucleotide = nucleotides[rand() % 4];  // Get a random nucleotide
        } while (new_nucleotide == sequence[position]);  // Ensure it's a mismatch

        sequence[position] = new_nucleotide;  // Change nucleotide to create a mismatch
    }
}

void print_sequences(const char *original, const char sequences[SEQUENCE_COUNT][DNA_LENGTH + 1]) {
    printf("Original Sequence: %s\n", original);
    printf("\nSimulated Sequences with Mismatches:\n");
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

int main() {
    srand(time(NULL));  // Seed for random number generation
    char original_dna[DNA_LENGTH + 1];
    char simulated_sequences[SEQUENCE_COUNT][DNA_LENGTH + 1];

    // Step 1: Generate the original DNA sequence
    generate_random_dna(original_dna, DNA_LENGTH);
    
    // Step 2: Simulate mismatches and generate sequences
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        simulate_mismatches(original_dna, simulated_sequences[i], MAX_MISMATCHES);
    }
    
    // Step 3: Print the original and simulated sequences
    print_sequences(original_dna, simulated_sequences);
    
    return 0;
}