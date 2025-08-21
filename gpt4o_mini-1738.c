//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 1000
#define READ_LENGTH 50
#define NUM_READS 20

// Function to generate a random DNA sequence
void generate_dna_sequence(char *sequence, int length) {
    const char *nucleotides = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate sequencing reads from a given DNA sequence
void simulate_reads(const char *dna_sequence, char reads[NUM_READS][READ_LENGTH + 1]) {
    int sequence_length = strlen(dna_sequence);
    for (int i = 0; i < NUM_READS; i++) {
        int start = rand() % (sequence_length - READ_LENGTH);
        strncpy(reads[i], &dna_sequence[start], READ_LENGTH);
        reads[i][READ_LENGTH] = '\0'; // Null-terminate each read
    }
}

// Function to analyze the generated reads
void analyze_reads(char reads[NUM_READS][READ_LENGTH + 1]) {
    int nucleotide_counts[4] = {0, 0, 0, 0}; // A, C, G, T

    for (int i = 0; i < NUM_READS; i++) {
        for (int j = 0; j < READ_LENGTH; j++) {
            switch (reads[i][j]) {
                case 'A': nucleotide_counts[0]++; break;
                case 'C': nucleotide_counts[1]++; break;
                case 'G': nucleotide_counts[2]++; break;
                case 'T': nucleotide_counts[3]++; break;
            }
        }
    }

    printf("Nucleotide counts in reads:\n");
    printf("A: %d\nC: %d\nG: %d\nT: %d\n", nucleotide_counts[0], nucleotide_counts[1], nucleotide_counts[2], nucleotide_counts[3]);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char dna_sequence[SEQUENCE_LENGTH + 1];
    generate_dna_sequence(dna_sequence, SEQUENCE_LENGTH);

    printf("Generated DNA Sequence:\n");
    printf("%s\n\n", dna_sequence);

    char reads[NUM_READS][READ_LENGTH + 1];
    simulate_reads(dna_sequence, reads);

    printf("Simulated Reads:\n");
    for (int i = 0; i < NUM_READS; i++) {
        printf("Read %d: %s\n", i + 1, reads[i]);
    }
    printf("\n");

    analyze_reads(reads);

    return 0;
}