//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DNA_LENGTH 1000      // Length of the DNA sequence
#define SEQ_ERROR_RATE 0.05  // Error rate for sequencing
#define NUCLEOTIDES "ACGT"   // Possible nucleotides

// Function prototypes
void generate_random_dna(char *dna, int length);
void simulate_sequencing(char *original, char *sequenced);
void introduce_errors(char *sequence, double error_rate);
void display_sequences(const char *original, const char *sequenced);

int main() {
    srand(time(0)); // Seed the random number generator
    char original_dna[DNA_LENGTH + 1];
    char sequenced_dna[DNA_LENGTH + 1];

    generate_random_dna(original_dna, DNA_LENGTH);
    
    // Simulate sequencing the original DNA
    simulate_sequencing(original_dna, sequenced_dna);
    
    // Display results
    display_sequences(original_dna, sequenced_dna);

    return 0;
}

// Function to generate a random DNA sequence
void generate_random_dna(char *dna, int length) {
    for (int i = 0; i < length; i++) {
        int index = rand() % 4; // Random index for A, C, G, T
        dna[i] = NUCLEOTIDES[index];
    }
    dna[length] = '\0'; // Null-terminate the string
}

// Function to simulate DNA sequencing with potential errors
void simulate_sequencing(char *original, char *sequenced) {
    strcpy(sequenced, original); // Start with the original
    introduce_errors(sequenced, SEQ_ERROR_RATE); // Introduce errors
}

// Function to introduce random errors to a DNA sequence
void introduce_errors(char *sequence, double error_rate) {
    for (int i = 0; i < DNA_LENGTH; i++) {
        if ((double)rand() / RAND_MAX < error_rate) {
            int index = rand() % 4; // Random nucleotide to replace
            sequence[i] = NUCLEOTIDES[index];
        }
    }
}

// Function to display the original and sequenced DNA
void display_sequences(const char *original, const char *sequenced) {
    printf("Original DNA Sequence:  %s\n", original);
    printf("Sequenced DNA with Errors: %s\n", sequenced);
    
    // Compare sequences and count errors
    int error_count = 0;
    for (int i = 0; i < DNA_LENGTH; i++) {
        if (original[i] != sequenced[i]) {
            error_count++;
        }
    }
    printf("Number of Sequencing Errors: %d\n", error_count);
}