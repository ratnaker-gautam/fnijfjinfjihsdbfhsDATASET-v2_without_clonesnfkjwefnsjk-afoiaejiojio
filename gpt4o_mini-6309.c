//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 100
#define NUMBER_OF_SEQUENCES 5
#define MAX_MUTATIONS 10

const char NUCLEOTIDES[] = {'A', 'T', 'C', 'G'};

// Function to generate a random nucleotide
char random_nucleotide() {
    return NUCLEOTIDES[rand() % 4];
}

// Function to generate a random DNA sequence of given length
void generate_dna_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = random_nucleotide();
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to introduce mutations into a sequence
void mutate_sequence(char *sequence, int num_mutations) {
    for (int i = 0; i < num_mutations; i++) {
        int pos = rand() % strlen(sequence);
        sequence[pos] = random_nucleotide(); // Replace nucleotide at pos
    }
}

// Function to print a DNA sequence
void print_sequence(const char *sequence, const char *label) {
    printf("%s: %s\n", label, sequence);
}

// Main function
int main() {
    srand(time(NULL)); // Seed for random number generation

    char original_sequences[NUMBER_OF_SEQUENCES][MAX_SEQUENCE_LENGTH + 1];
    char mutated_sequences[NUMBER_OF_SEQUENCES][MAX_SEQUENCE_LENGTH + 1];

    // Generate original sequences
    for (int i = 0; i < NUMBER_OF_SEQUENCES; i++) {
        generate_dna_sequence(original_sequences[i], rand() % (MAX_SEQUENCE_LENGTH - 20) + 20);
    }

    // Display original sequences
    printf("Original DNA Sequences:\n");
    for (int i = 0; i < NUMBER_OF_SEQUENCES; i++) {
        print_sequence(original_sequences[i], "Sequence");
    }

    // Mutate sequences and display them
    printf("\nMutated DNA Sequences:\n");
    for (int i = 0; i < NUMBER_OF_SEQUENCES; i++) {
        strcpy(mutated_sequences[i], original_sequences[i]); // Copy original to mutated
        int num_mutations = rand() % MAX_MUTATIONS; // Random number of mutations
        mutate_sequence(mutated_sequences[i], num_mutations);
        print_sequence(mutated_sequences[i], "Mutated Sequence");
    }

    return 0;
}