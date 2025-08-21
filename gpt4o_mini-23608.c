//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DNA_LENGTH 1000
#define MAX_SEQUENCES 10
#define MAX_ANCHORS 5
#define SEQUENCE_NAME_LENGTH 50

// Possible DNA nucleotides
const char nucleotides[] = {'A', 'T', 'C', 'G'};

// Sequence structure
typedef struct {
    char name[SEQUENCE_NAME_LENGTH];
    char sequence[DNA_LENGTH + 1]; // +1 for null terminator
} DNASequence;

// Function to generate a random DNA sequence
void generate_random_dna_sequence(DNASequence *seq) {
    for (int i = 0; i < DNA_LENGTH; i++) {
        seq->sequence[i] = nucleotides[rand() % 4];
    }
    seq->sequence[DNA_LENGTH] = '\0'; // Null-terminate the string
}

// Function to print the details of a DNA sequence
void print_dna_sequence(const DNASequence *seq) {
    printf("Name: %s\n", seq->name);
    printf("Sequence: %.50s... (%d base pairs)\n", seq->sequence, DNA_LENGTH);
}

// Function to create random DNA sequences
void create_random_dna_sequences(DNASequence sequences[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(sequences[i].name, sizeof(sequences[i].name), "Sequence_%d", i + 1);
        generate_random_dna_sequence(&sequences[i]);
    }
}

// Function to simulate sequencing reads with noise
void simulate_sequencing_reads(const DNASequence *seq, int reads_count, int noise_rate) {
    printf("Simulating sequencing reads for %s...\n", seq->name);
    for (int i = 0; i < reads_count; i++) {
        int start_index = rand() % (DNA_LENGTH - 50); // Random start point
        printf("Read %d: ", i + 1);
        for (int j = 0; j < 50; j++) {
            // Introduce noise based on noise_rate
            if (rand() % 100 < noise_rate) {
                printf("%c", nucleotides[rand() % 4]); // Random nucleotide
            } else {
                printf("%c", seq->sequence[start_index + j]);
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed for random number generation
    
    DNASequence sequences[MAX_SEQUENCES];
    create_random_dna_sequences(sequences, MAX_SEQUENCES);

    // Print and simulate sequencing for each sequence
    for (int i = 0; i < MAX_SEQUENCES; i++) {
        print_dna_sequence(&sequences[i]);
        int noise_rate = rand() % 20; // Noise rate between 0-19%
        simulate_sequencing_reads(&sequences[i], 5, noise_rate); // 5 reads per sequence
        printf("\n");
    }

    return 0;
}