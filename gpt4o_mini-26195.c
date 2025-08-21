//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 50
#define NUM_SEQUENCES 10

// Function to generate a random DNA sequence consisting of 'A', 'C', 'G', 'T'
void generate_dna_sequence(char *sequence) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[SEQUENCE_LENGTH] = '\0'; // Null terminate the string
}

// Function to mutate a sequence at a randomly chosen position
void mutate_sequence(char *sequence) {
    int pos = rand() % SEQUENCE_LENGTH;
    const char nucleotides[] = "ACGT";
    char new_nucleotide;
    do {
        new_nucleotide = nucleotides[rand() % 4]; // New nucleotide different from the current one
    } while (new_nucleotide == sequence[pos]);
    sequence[pos] = new_nucleotide; // Mutate the sequence
}

// Function to simulate sequencing error in a DNA sequence
void introduce_sequencing_error(char *sequence) {
    int error_count = rand() % 3; // Random errors to be introduced (0 to 2)
    for (int i = 0; i < error_count; i++) {
        mutate_sequence(sequence);
    }
}

// Function to print sequences
void print_sequences(char sequences[][SEQUENCE_LENGTH + 1]) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

// Main function to orchestrate the simulation
int main() {
    srand(time(NULL)); // Seed random number generator
    
    // Array to hold randomly generated DNA sequences
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];
    
    // Generate sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_dna_sequence(sequences[i]);
        introduce_sequencing_error(sequences[i]); // Introduce errors
    }
    
    // Print original and mutated sequences
    printf("Generated DNA Sequences with possible sequencing errors:\n");
    print_sequences(sequences);

    return 0;
}