//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of nucleotides to sequence
#define SEQUENCE_LENGTH 1000

// Define the four nucleotide types
#define A 'A'
#define C 'C'
#define G 'G'
#define T 'T'

// Function to generate a random nucleotide
char rand_nucleotide() {
    int rand_num = rand() % 4;
    switch (rand_num) {
        case 0:
            return A;
        case 1:
            return C;
        case 2:
            return G;
        case 3:
            return T;
        default:
            return A;
    }
}

// Function to print the generated sequence
void print_sequence(char* sequence) {
    printf("Sequence: %s\n", sequence);
}

// Main function
int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Initialize the sequence with random nucleotides
    char sequence[SEQUENCE_LENGTH];
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        sequence[i] = rand_nucleotide();
    }

    // Print the generated sequence
    print_sequence(sequence);

    return 0;
}