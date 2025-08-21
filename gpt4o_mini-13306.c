//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define SEQUENCES_TO_SIMULATE 5
#define NUCLEOTIDES "ACGT"

// Function prototypes
void generateGenome(char *genome, int length);
void simulateSequencing(char *genome, char *sequence);
void introduceMutation(char *sequence);
void printSequence(const char *sequence);

int main() {
    srand(time(0)); // Seed for random number generation
    char genome[MAX_GENOME_LENGTH];
    char sequence[MAX_GENOME_LENGTH];

    // Generate a random genome
    generateGenome(genome, MAX_GENOME_LENGTH);
    printf("Generated Genome:\n");
    printSequence(genome);

    // Simulate sequencing multiple times
    for (int i = 0; i < SEQUENCES_TO_SIMULATE; i++) {
        printf("\nSimulating sequencing for sequence #%d:\n", i + 1);
        simulateSequencing(genome, sequence);
        printSequence(sequence);
    }

    return 0;
}

// Function to generate a random genome of given length
void generateGenome(char *genome, int length) {
    for (int i = 0; i < length; i++) {
        genome[i] = NUCLEOTIDES[rand() % 4]; // Randomly select A, C, G, or T
    }
    genome[length] = '\0'; // Null-terminate the string
}

// Function to simulate sequencing from genome
void simulateSequencing(char *genome, char *sequence) {
    int start_pos = rand() % (MAX_GENOME_LENGTH - 100); // Random start position
    int seq_length = 100 + (rand() % (MAX_GENOME_LENGTH - start_pos - 100)); // Random length up to the end

    // Copy part of the genome to sequence
    strncpy(sequence, genome + start_pos, seq_length);
    sequence[seq_length] = '\0'; // Null-terminate the string

    // Introduce random mutations
    introduceMutation(sequence);
}

// Function to introduce mutations into the sequence
void introduceMutation(char *sequence) {
    int mutations = rand() % 10; // Random number of mutations (0-9)
    for (int i = 0; i < mutations; i++) {
        int pos = rand() % strlen(sequence);
        sequence[pos] = NUCLEOTIDES[rand() % 4]; // Replace a nucleotide with a random one
    }
}

// Function to print the sequence
void printSequence(const char *sequence) {
    printf("%s\n", sequence);
}