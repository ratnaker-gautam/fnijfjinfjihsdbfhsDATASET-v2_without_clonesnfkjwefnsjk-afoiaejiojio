//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define NUM_SEQUENCES 10

// Define DNA bases
const char *bases = "ACGT";

// Function to generate a random DNA sequence
void generate_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = bases[rand() % 4]; // Randomly select a base
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to mutate a DNA sequence
void mutate_sequence(char *sequence, int mutation_rate) {
    for (int i = 0; i < strlen(sequence); i++) {
        if (rand() % 100 < mutation_rate) {
            sequence[i] = bases[rand() % 4]; // Change base
        }
    }
}

// Function to print the DNA sequence in a retro style
void print_sequence(const char *sequence, int index) {
    printf("\nSequence %d: ", index);
    for (int i = 0; i < strlen(sequence); i++) {
        switch (sequence[i]) {
            case 'A': printf("\033[1;32m%c\033[0m", sequence[i]); break; // Green for 'A'
            case 'C': printf("\033[1;34m%c\033[0m", sequence[i]); break; // Blue for 'C'
            case 'G': printf("\033[1;36m%c\033[0m", sequence[i]); break; // Cyan for 'G'
            case 'T': printf("\033[1;31m%c\033[0m", sequence[i]); break; // Red for 'T'
        }
    }
}

// Main function to simulate genome sequencing
int main() {
    srand(time(NULL)); // Seed for randomness
    char sequences[NUM_SEQUENCES][MAX_LENGTH + 1]; // Array of sequences

    printf("******************************\n");
    printf("*  Welcome to DNA Sequencer!  *\n");
    printf("******************************\n");

    // Generate initial DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int length = rand() % (MAX_LENGTH - 20 + 1) + 20; // Random length between 20 and 100
        generate_sequence(sequences[i], length);
        print_sequence(sequences[i], i + 1); // Print original sequence
    }

    // Mutate sequences
    printf("\nMutating sequences...\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int mutation_rate = rand() % 31; // Mutation rate between 0 and 30%
        mutate_sequence(sequences[i], mutation_rate);
        print_sequence(sequences[i], i + 1); // Print mutated sequence
    }

    printf("\nDone with simulation! See you next time!\n");
    return 0;
}