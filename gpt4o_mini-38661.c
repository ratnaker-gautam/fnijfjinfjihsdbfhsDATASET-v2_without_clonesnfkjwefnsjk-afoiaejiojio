//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DNA_LENGTH 100
#define NUM_SEQUENCES 10

// Function to generate a random DNA sequence
void generate_dna_sequence(char *sequence, int length) {
    char dna_bases[4] = {'A', 'T', 'C', 'G'};
    for (int i = 0; i < length; i++) {
        sequence[i] = dna_bases[rand() % 4];
    }
    sequence[length] = '\0';  // Null-terminate the string
}

// Function to perform the basic comparison of two sequences
int compare_sequences(const char *seq1, const char *seq2) {
    return strcmp(seq1, seq2);
}

// Function to calculate the percentage similarity between two sequences
float calculate_similarity(const char *seq1, const char *seq2) {
    int length = strlen(seq1);
    int matches = 0;

    for (int i = 0; i < length; i++) {
        if (seq1[i] == seq2[i]) {
            matches++;
        }
    }

    return (float)matches / length * 100;
}

// Function to simulate DNA sequencing
void simulate_dna_sequencing(int num_sequences) {
    char sequences[NUM_SEQUENCES][DNA_LENGTH + 1];
    
    // Generate sequences
    for (int i = 0; i < num_sequences; i++) {
        generate_dna_sequence(sequences[i], DNA_LENGTH);
        printf("Sequence %d: %s\n", i, sequences[i]);
    }

    // Compare sequences
    for (int i = 0; i < num_sequences; i++) {
        for (int j = i + 1; j < num_sequences; j++) {
            int comparison = compare_sequences(sequences[i], sequences[j]);
            float similarity = calculate_similarity(sequences[i], sequences[j]);
            printf("Comparing Sequence %d with Sequence %d: ", i, j);
            printf("Comparison Result: %s, Similarity: %.2f%%\n", 
                   comparison == 0 ? "Identical" : "Different", similarity);
        }
    }
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    printf("DNA Sequencing Simulator\n");
    printf("===========================\n");
    
    int num_sequences = NUM_SEQUENCES;
    simulate_dna_sequencing(num_sequences);
    
    printf("\nSimulation completed successfully.\n");
    return 0;
}