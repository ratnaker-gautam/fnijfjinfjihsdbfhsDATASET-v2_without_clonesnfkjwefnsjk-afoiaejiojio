//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 10
#define MAX_MUTATIONS 5

const char nucleotides[] = {'A', 'T', 'C', 'G'};

// Function to generate a random DNA sequence
void generate_dna_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null terminate the string
}

// Function to mutate a DNA sequence
void mutate_dna_sequence(char* sequence, int num_mutations) {
    int seq_len = strlen(sequence);
    for (int i = 0; i < num_mutations; i++) {
        int pos = rand() % seq_len;
        char original_nucleotide = sequence[pos];
        char new_nucleotide;

        // Pick a different nucleotide to mutate
        do {
            new_nucleotide = nucleotides[rand() % 4];
        } while (new_nucleotide == original_nucleotide);

        sequence[pos] = new_nucleotide;
    }
}

// Function to print the sequences to a file
void print_sequences_to_file(const char* filename, char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s for writing\n", filename);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        fprintf(file, ">Sequence_%d\n%s\n", i + 1, sequences[i]);
    }

    fclose(file);
}

// Function to print the sequences to standard output
void print_sequences_to_console(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf(">Sequence_%d\n%s\n", i + 1, sequences[i]);
    }
}

// Main function
int main() {
    srand(time(0)); // Seed for random number generation

    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];
    
    // Generate random DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_dna_sequence(sequences[i], SEQUENCE_LENGTH);
        // Introduce random mutations to some sequences
        int mutations = rand() % (MAX_MUTATIONS + 1);
        mutate_dna_sequence(sequences[i], mutations);
    }

    // Print sequences to console
    printf("Generated DNA Sequences:\n");
    print_sequences_to_console(sequences);

    // Save sequences to a file
    const char* filename = "dna_sequences.txt";
    print_sequences_to_file(filename, sequences);
    printf("\nSequences also written to %s\n", filename);

    return 0;
}