//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 5

// Function declarations
void generateRandomDNA(char *sequence, int length);
void simulateSequencing(char *sequence, int numReads);
void printSequence(char *sequence);
void printSeparator();

int main() {
    srand(time(0)); // Seed random number generator for variability!
    
    // Define an array of sequences
    char dnaSequence[MAX_SEQUENCE_LENGTH];
    printf("🌟 Welcome to the Genome Sequencing Simulator! 🌟\n");
    
    // Generate a random DNA sequence
    generateRandomDNA(dnaSequence, MAX_SEQUENCE_LENGTH);
    
    // Print the generated sequence
    printSeparator();
    printf("Generated DNA Sequence:\n");
    printSequence(dnaSequence);
    
    // Simulate sequencing
    printf("\n🎤 Simulating sequencing...\n");
    simulateSequencing(dnaSequence, NUM_SEQUENCES);
    
    printf("\n🚀 Sequencing simulation complete! 🎉\n");
    return 0;
}

// Generate a random DNA sequence consisting of A, T, C, G
void generateRandomDNA(char *sequence, int length) {
    const char *nucleotides = "ATCG";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Simulate sequencing by printing short reads of the original sequence
void simulateSequencing(char *sequence, int numReads) {
    int readLength = 50; // Fixed-length reads
    for (int i = 0; i < numReads; i++) {
        int start = rand() % (MAX_SEQUENCE_LENGTH - readLength);
        printf("Read %d: ", i + 1);
        for (int j = 0; j < readLength; j++) {
            printf("%c", sequence[start + j]);
        }
        printf("\n");
    }
}

// Print the DNA sequence in a formatted way
void printSequence(char *sequence) {
    int length = strlen(sequence);
    for (int i = 0; i < length; i++) {
        putchar(sequence[i]);
        if ((i + 1) % 50 == 0) { // Print a new line every 50 characters
            printf("\n");
        }
    }
    printf("\n");
}

// Print a simple separator for better readability
void printSeparator() {
    printf("\n-----------------------------\n");
}