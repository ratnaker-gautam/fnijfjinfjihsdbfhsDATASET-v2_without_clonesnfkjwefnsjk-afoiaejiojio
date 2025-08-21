//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the nucleotide bases
#define A 0
#define C 1
#define G 2
#define T 3

// Define the DNA sequence length
#define DNA_SEQUENCE_LENGTH 1000

// Function to generate a random nucleotide base
int generateNucleotideBase() {
    int randomBase;
    randomBase = rand() % 4;
    return randomBase;
}

// Function to generate a random DNA sequence
void generateDNA(char *dnaSequence) {
    int i;
    for (i = 0; i < DNA_SEQUENCE_LENGTH; i++) {
        dnaSequence[i] = generateNucleotideBase();
    }
}

// Function to print the DNA sequence
void printDNA(char *dnaSequence) {
    int i;
    for (i = 0; i < DNA_SEQUENCE_LENGTH; i++) {
        printf("%c", dnaSequence[i]);
    }
    printf("\n");
}

int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate a random DNA sequence
    char dnaSequence[DNA_SEQUENCE_LENGTH + 1];
    generateDNA(dnaSequence);

    // Print the DNA sequence
    printf("Random DNA Sequence:\n");
    printDNA(dnaSequence);

    return 0;
}