//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10
#define MUTATION_RATE 0.05  // 5% mutation rate

const char NUCLEOTIDES[] = {'A', 'T', 'C', 'G'};

// Function to generate a random DNA sequence
void generate_random_dna(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = NUCLEOTIDES[rand() % 4];
    }
    sequence[length] = '\0';  // Null-terminate the string
}

// Function to randomly mutate the DNA sequence
void mutate_dna(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        if ((rand() / (float)RAND_MAX) < MUTATION_RATE) {
            sequence[i] = NUCLEOTIDES[rand() % 4];  // Mutate the nucleotide
        }
    }
}

// Function to print the DNA sequences
void print_sequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

// Function to compare two DNA sequences and calculate similarity
float calculate_similarity(const char *seq1, const char *seq2, int length) {
    int matches = 0;
    for (int i = 0; i < length; i++) {
        if (seq1[i] == seq2[i]) {
            matches++;
        }
    }
    return (matches / (float)length) * 100;  // Similarity percentage
}

// Function to simulate genome sequencing
void simulate_genome_sequencing() {
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];  // Array to hold sequences
    srand(time(NULL));  // Seed random number generator

    // Generate and mutate sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_dna(sequences[i], SEQUENCE_LENGTH);
        mutate_dna(sequences[i], SEQUENCE_LENGTH);
    }

    // Print generated sequences
    printf("Generated DNA Sequences:\n");
    print_sequences(sequences);

    // Compare sequences and display similarities
    printf("\nSimilarity Comparisons:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        for (int j = i + 1; j < NUM_SEQUENCES; j++) {
            float similarity = calculate_similarity(sequences[i], sequences[j], SEQUENCE_LENGTH);
            printf("Similarity between Sequence %d and Sequence %d: %.2f%%\n", i + 1, j + 1, similarity);
        }
    }
}

int main() {
    printf("Welcome to the C Genome Sequencing Simulator!\n");
    simulate_genome_sequencing();
    return 0;
}