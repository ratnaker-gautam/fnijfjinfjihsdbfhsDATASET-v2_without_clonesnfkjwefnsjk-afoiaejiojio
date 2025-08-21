//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define READ_LENGTH 50
#define NUM_READS 100
#define NUCLEOTIDES "ACGT"

// Function prototypes
void generate_random_dna_sequence(char *sequence, int length);
void simulate_sequencing(const char *dna_sequence);
void extract_reads(const char *dna_sequence, char reads[NUM_READS][READ_LENGTH + 1]);
void display_results(const char reads[NUM_READS][READ_LENGTH + 1]);

int main() {
    srand(time(NULL));  // Seed for randomness
    char dna_sequence[MAX_SEQUENCE_LENGTH + 1];

    // Step 1: Generate random DNA sequence
    generate_random_dna_sequence(dna_sequence, MAX_SEQUENCE_LENGTH);
    printf("Generated DNA Sequence: %s\n\n", dna_sequence);

    // Step 2: Simulate sequencing
    simulate_sequencing(dna_sequence);

    return 0;
}

void generate_random_dna_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = NUCLEOTIDES[rand() % 4];  // Randomly select A, C, G, T
    }
    sequence[length] = '\0';  // Null-terminate the string
}

void simulate_sequencing(const char *dna_sequence) {
    char reads[NUM_READS][READ_LENGTH + 1];

    // Step 3: Extract reads from the DNA sequence
    extract_reads(dna_sequence, reads);

    // Step 4: Display sequencing results
    display_results(reads);
}

void extract_reads(const char *dna_sequence, char reads[NUM_READS][READ_LENGTH + 1]) {
    int dna_length = strlen(dna_sequence);
    
    for (int i = 0; i < NUM_READS; i++) {
        int start_pos = rand() % (dna_length - READ_LENGTH + 1);
        strncpy(reads[i], &dna_sequence[start_pos], READ_LENGTH);
        reads[i][READ_LENGTH] = '\0'; // Null-terminate each read
    }
}

void display_results(const char reads[NUM_READS][READ_LENGTH + 1]) {
    printf("Sampled DNA Reads:\n");
    for (int i = 0; i < NUM_READS; i++) {
        printf("Read %d: %s\n", i + 1, reads[i]);
    }
}