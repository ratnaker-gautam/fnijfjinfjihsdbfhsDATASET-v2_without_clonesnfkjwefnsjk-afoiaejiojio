//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10
#define MAX_MUTATIONS 5
#define NUCLEOTIDES "ACGT"

// Function to generate a random nucleotide
char random_nucleotide() {
    return NUCLEOTIDES[rand() % 4];
}

// Function to generate a random DNA sequence
void generate_dna_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = random_nucleotide();
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to introduce mutations into a DNA sequence
void mutate_sequence(char *sequence, int num_mutations) {
    int length = strlen(sequence);
    for (int i = 0; i < num_mutations; i++) {
        int position = rand() % length; // Select a random position to mutate
        char new_nucleotide;
        do {
            new_nucleotide = random_nucleotide();
        } while (new_nucleotide == sequence[position]); // Ensure it's a different nucleotide
        sequence[position] = new_nucleotide; // Mutate the nucleotide
    }
}

// Function to print the DNA sequence
void print_sequence(char *title, char *sequence) {
    printf("%s: %s\n", title, sequence);
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator

    // Array to store DNA sequences
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];

    // Generate basic sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_dna_sequence(sequences[i], SEQUENCE_LENGTH);
        print_sequence("Original Sequence", sequences[i]);
    }
    
    // Create mutated sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        char mutated_sequence[SEQUENCE_LENGTH + 1];
        strcpy(mutated_sequence, sequences[i]); // Copy original sequence

        int mutations = rand() % (MAX_MUTATIONS + 1); // Randomly choose number of mutations
        mutate_sequence(mutated_sequence, mutations);
        print_sequence("Mutated Sequence", mutated_sequence);
    }

    // Comparison of original vs mutated sequences
    printf("\nComparison of Original and Mutated Sequences:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("\nOriginal Sequence %d: %s\n", i + 1, sequences[i]);
        char mutated_sequence[SEQUENCE_LENGTH + 1];
        strcpy(mutated_sequence, sequences[i]); // Copy original sequence

        int mutations = rand() % (MAX_MUTATIONS + 1); // Randomly choose number of mutations
        mutate_sequence(mutated_sequence, mutations);
        printf("Mutated Sequence %d: %s\n", i + 1, mutated_sequence);
    }

    return 0;
}