//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALPHABET_SIZE 4
#define MAX_MUTATIONS 10

// Define the alphabet for the DNA sequence
char alphabet[MAX_ALPHABET_SIZE] = {'A', 'C', 'G', 'T'};

// Function to generate a random DNA sequence
void generateSequence(char* sequence, int length) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        sequence[i] = alphabet[rand() % MAX_ALPHABET_SIZE];
    }
    sequence[length] = '\0';
}

// Function to print a DNA sequence
void printSequence(char* sequence) {
    printf("%s\n", sequence);
}

// Function to mutate a DNA sequence
void mutateSequence(char* sequence, int numMutations) {
    for (int i = 0; i < numMutations; i++) {
        int index = rand() % strlen(sequence);
        char currentChar = sequence[index];
        int newCharIndex = rand() % MAX_ALPHABET_SIZE;
        sequence[index] = alphabet[newCharIndex];
    }
}

// Main function to simulate genome sequencing
int main() {
    char originalSequence[MAX_SEQUENCE_LENGTH];
    char mutatedSequence[MAX_SEQUENCE_LENGTH];

    // Generate a random DNA sequence
    generateSequence(originalSequence, rand() % MAX_SEQUENCE_LENGTH + 1);

    // Print the original sequence
    printf("Original Sequence:\n");
    printSequence(originalSequence);

    // Mutate the sequence
    mutateSequence(originalSequence, rand() % MAX_MUTATIONS + 1);

    // Print the mutated sequence
    printf("Mutated Sequence:\n");
    printSequence(originalSequence);

    // Simulate genome sequencing by comparing the original and mutated sequences
    int numDifferences = 0;
    for (int i = 0; i < strlen(originalSequence); i++) {
        if (originalSequence[i]!= mutatedSequence[i]) {
            numDifferences++;
        }
    }

    // Print the number of differences between the sequences
    printf("Number of Differences: %d\n", numDifferences);

    return 0;
}