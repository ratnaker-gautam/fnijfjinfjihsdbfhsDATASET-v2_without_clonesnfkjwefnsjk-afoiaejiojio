//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define MUTATION_RATE 0.05 // 5% mutation rate
#define SEQUENCE_COUNT 2
#define MAX_ALIGNMENT_SIZE 100

char nucleotides[] = {'A', 'C', 'G', 'T'};

// Function to generate a random DNA sequence
void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to introduce mutations into a DNA sequence based on the mutation rate
void mutate_sequence(char *sequence, float mutation_rate) {
    for (int i = 0; sequence[i] != '\0'; i++) {
        if ((float) rand() / RAND_MAX < mutation_rate) {
            // Introduce a mutation
            char original = sequence[i];
            char new_nucleotide;
            do {
                new_nucleotide = nucleotides[rand() % 4];
            } while (new_nucleotide == original); // Ensure it's a different nucleotide
            sequence[i] = new_nucleotide; // Mutate the sequence
        }
    }
}

// Function to perform a simple sequence alignment
void align_sequences(const char *seq1, const char *seq2) {
    int len1 = strlen(seq1);
    int len2 = strlen(seq2);
    printf("\nAlignment:\n");
    for (int i = 0; i < len1; i++) {
        printf("%c", seq1[i]);
    }
    printf("\n");
    for (int j = 0; j < len2; j++) {
        printf("%c", seq2[j]);
    }
    printf("\n\nHamming Distance: %d\n", hamming_distance(seq1, seq2));
}

// Function to calculate the Hamming distance between two sequences
int hamming_distance(const char *seq1, const char *seq2) {
    int distance = 0;
    int len1 = strlen(seq1);
    int len2 = strlen(seq2);
    
    int min_length = len1 < len2 ? len1 : len2; // Compare up to the shorter length
    for (int i = 0; i < min_length; i++) {
        if (seq1[i] != seq2[i]) distance++;
    }
    distance += abs(len1 - len2); // Add the length difference for remaining characters
    return distance;
}

// Main function
int main(void) {
    srand(time(NULL)); // Seed random number generator
    printf("Welcome to the DNA Genome Sequencing Simulator!\n");
    
    char sequences[SEQUENCE_COUNT][MAX_GENOME_LENGTH + 1];
    int sequence_length = 100; // Set length of each DNA sequence

    // Generate random sequences
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        generate_random_sequence(sequences[i], sequence_length);
        printf("Generated Sequence %d: %s\n", i + 1, sequences[i]);
    }

    // Introduce mutations to the first sequence
    printf("\nIntroducing mutations...\n");
    mutate_sequence(sequences[0], MUTATION_RATE);
    printf("Mutated Sequence 1: %s\n", sequences[0]);
    printf("Unchanged Sequence 2: %s\n", sequences[1]);

    // Align the sequences
    align_sequences(sequences[0], sequences[1]);

    return 0;
}