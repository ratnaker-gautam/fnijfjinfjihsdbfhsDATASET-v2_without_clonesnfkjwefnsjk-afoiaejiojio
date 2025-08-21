//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 5

// Function prototypes
void generateRandomSequence(char *sequence, int length);
void analyzeSequence(const char *sequence);
void displayResults(const char *sequence, int aCount, int tCount, int gCount, int cCount);

int main() {
    char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH];
    srand(time(NULL)); // Seed for randomness

    printf("Welcome to the C Genome Sequencing Simulator!\n\n");
    
    // Generate random DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generateRandomSequence(sequences[i], MAX_SEQUENCE_LENGTH - 1);
        sequences[i][MAX_SEQUENCE_LENGTH - 1] = '\0'; // Null-terminate the string
        printf("Generated Sequence %d: %s\n", i + 1, sequences[i]);
    }
    
    printf("\nAnalyzing sequences...\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        analyzeSequence(sequences[i]);
    }

    printf("\nThank you for using the C Genome Sequencing Simulator. Let's simulate again soon!\n");
    return 0;
}

// Function to generate a random DNA sequence
void generateRandomSequence(char *sequence, int length) {
    const char nucleotides[] = "ACGT"; // The four nucleotides
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4]; // Randomly select a nucleotide
    }
}

// Function to analyze the sequence and count nucleotides
void analyzeSequence(const char *sequence) {
    int aCount = 0, tCount = 0, gCount = 0, cCount = 0;

    // Count occurrences of each nucleotide
    for (int i = 0; sequence[i] != '\0'; i++) {
        switch (sequence[i]) {
            case 'A': aCount++; break;
            case 'T': tCount++; break;
            case 'G': gCount++; break;
            case 'C': cCount++; break;
        }
    }

    // Display results for the current sequence
    displayResults(sequence, aCount, tCount, gCount, cCount);
}

// Function to display the results of the analysis
void displayResults(const char *sequence, int aCount, int tCount, int gCount, int cCount) {
    int total = aCount + tCount + gCount + cCount;

    printf("\nAnalysis of sequence: %s\n", sequence);
    printf("A: %d (%.2f%%)\n", aCount, (aCount / (float)total) * 100);
    printf("T: %d (%.2f%%)\n", tCount, (tCount / (float)total) * 100);
    printf("G: %d (%.2f%%)\n", gCount, (gCount / (float)total) * 100);
    printf("C: %d (%.2f%%)\n", cCount, (cCount / (float)total) * 100);
}