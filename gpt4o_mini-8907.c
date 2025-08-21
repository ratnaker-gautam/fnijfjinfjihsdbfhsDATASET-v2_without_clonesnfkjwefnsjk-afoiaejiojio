//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 50
#define NUM_SEQUENCES 10

// Enum to represent nucleotide types
typedef enum { A, T, C, G } Nucleotide;

// Function prototypes
void generateRandomSequence(char *sequence, int length);
void mutateSequence(char *sequence, int mutation_rate);
void printSequence(const char *sequence);
void displaySequences(const char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH]);
void saveToFile(const char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH], const char *filename);

int main() {
    srand((unsigned int)time(NULL)); // Seed for random number generation
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH];

    // Generate random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generateRandomSequence(sequences[i], SEQUENCE_LENGTH);
    }

    // Print the original sequences
    printf("Original Sequences:\n");
    displaySequences(sequences);

    // Mutate the sequences with a mutation rate of 10%
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        mutateSequence(sequences[i], 10);
    }

    // Print the mutated sequences
    printf("\nMutated Sequences:\n");
    displaySequences(sequences);

    // Save sequences to file
    saveToFile(sequences, "genome_sequences.txt");
    printf("\nSequences saved to genome_sequences.txt\n");

    return 0;
}

// Function to generate a random DNA sequence
void generateRandomSequence(char *sequence, int length) {
    const char *nucleotides = "ATCG";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4]; // Randomly choose A, T, C, or G
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to mutate a sequence based on the mutation rate
void mutateSequence(char *sequence, int mutation_rate) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (rand() % 100 < mutation_rate) { // Probability check for mutation
            // Randomly change the nucleotide
            char new_nucleotide;
            do {
                new_nucleotide = "ATCG"[rand() % 4];
            } while (new_nucleotide == sequence[i]); // Ensure it's a different nucleotide
            sequence[i] = new_nucleotide;
        }
    }
}

// Function to print the sequence
void printSequence(const char *sequence) {
    printf("%s\n", sequence);
}

// Function to display all sequences
void displaySequences(const char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH]) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("%d: ", i + 1);
        printSequence(sequences[i]);
    }
}

// Function to save sequences to a file
void saveToFile(const char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH], const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open file for writing");
        return; // exit the function if file opening fails
    }
    
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        fprintf(file, "%s\n", sequences[i]);
    }

    fclose(file);
}