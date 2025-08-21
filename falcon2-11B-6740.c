//Falcon2-11B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the DNA sequence length
#define SEQUENCE_LENGTH 1000

// Define the DNA alphabet
#define A 'A'
#define C 'C'
#define G 'G'
#define T 'T'

int main(int argc, char *argv[]) {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random DNA sequence of the given length
    char sequence[SEQUENCE_LENGTH];
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        int random_index = rand() % 4;
        sequence[i] = (char) (random_index + 1);
    }

    // Print the generated DNA sequence
    printf("DNA Sequence:\n");
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        printf("%c", sequence[i]);
    }
    printf("\n");

    // Convert the DNA sequence to RNA
    char rna_sequence[SEQUENCE_LENGTH];
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (sequence[i] == A) {
            rna_sequence[i] = 'A';
        } else if (sequence[i] == T) {
            rna_sequence[i] = 'U';
        } else {
            rna_sequence[i] = sequence[i];
        }
    }

    // Print the RNA sequence
    printf("RNA Sequence:\n");
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        printf("%c", rna_sequence[i]);
    }
    printf("\n");

    // Convert the RNA sequence to protein
    char protein_sequence[SEQUENCE_LENGTH];
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (rna_sequence[i] == 'A') {
            protein_sequence[i] = 'M';
        } else if (rna_sequence[i] == 'C') {
            protein_sequence[i] = 'L';
        } else if (rna_sequence[i] == 'G') {
            protein_sequence[i] = 'I';
        } else if (rna_sequence[i] == 'U') {
            protein_sequence[i] = 'V';
        } else {
            protein_sequence[i] = 'X';
        }
    }

    // Print the protein sequence
    printf("Protein Sequence:\n");
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        printf("%c", protein_sequence[i]);
    }
    printf("\n");

    return 0;
}