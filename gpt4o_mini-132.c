//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100  // Length of the DNA sequence
#define NUM_SEQUENCES 10     // Number of sequences to generate

// Function to generate a random DNA sequence
void generate_random_sequence(char *sequence, int length) {
    const char nucleotides[] = "ACGT";   // String representing DNA nucleotides
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4]; // Pick a random nucleotide
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to print a DNA sequence
void print_sequence(const char *sequence) {
    printf("%s\n", sequence);
}

// Function to count nucleotide frequencies in a sequence
void count_nucleotide_frequencies(const char *sequence, int *counts) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        switch (sequence[i]) {
            case 'A':
                counts[0]++;
                break;
            case 'C':
                counts[1]++;
                break;
            case 'G':
                counts[2]++;
                break;
            case 'T':
                counts[3]++;
                break;
        }
    }
}

// Function to simulate sequencing by mutation
void simulate_mutation(char *sequence, float mutation_rate) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if ((float)rand() / RAND_MAX < mutation_rate) { // Random mutation based on mutation rate
            const char nucleotides[] = "ACGT";
            sequence[i] = nucleotides[rand() % 4]; // Replace with a different nucleotide
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]; // Array to hold the sequences
    int nucleotide_counts[NUM_SEQUENCES][4]; // Array to hold nucleotide counts (A, C, G, T)

    // Generate random DNA sequences and count their nucleotides
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_sequence(sequences[i], SEQUENCE_LENGTH);
        count_nucleotide_frequencies(sequences[i], nucleotide_counts[i]);
        printf("Original Sequence %d: ", i + 1);
        print_sequence(sequences[i]);
        printf("Frequencies - A: %d, C: %d, G: %d, T: %d\n", 
                nucleotide_counts[i][0], nucleotide_counts[i][1], 
                nucleotide_counts[i][2], nucleotide_counts[i][3]);
    }

    // Simulate sequencing by mutation for each sequence
    float mutation_rate = 0.05; // 5% mutation rate
    printf("\nSequences after mutation:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        char mutated_sequence[SEQUENCE_LENGTH + 1];
        strcpy(mutated_sequence, sequences[i]);
        simulate_mutation(mutated_sequence, mutation_rate);
        printf("Mutated Sequence %d: ", i + 1);
        print_sequence(mutated_sequence);

        // Count the frequencies in the mutated sequence
        int mutated_counts[4] = {0};
        count_nucleotide_frequencies(mutated_sequence, mutated_counts);
        printf("Frequencies after mutation - A: %d, C: %d, G: %d, T: %d\n", 
                mutated_counts[0], mutated_counts[1], 
                mutated_counts[2], mutated_counts[3]);
    }

    return 0;
}