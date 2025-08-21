//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1000
#define SEQUENCE_COUNT 5

// Function to generate a random DNA sequence of a specified length
void generateRandomDNA(char *sequence, int length) {
    const char nucleotides[] = "ACGT";
    
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null terminator for the string
}

// Function to simulate sequencing with potential errors
void simulateSequencing(char *original, char *sequenced, float errorRate) {
    int len = strlen(original);
    
    for (int i = 0; i < len; i++) {
        // Introduce an error based on the error rate
        if ((float)rand() / RAND_MAX < errorRate) {
            // Randomly choose a different nucleotide
            int randomIndex;
            do {
                randomIndex = rand() % 4; // Choose a different base
            } while (original[i] == "ACGT"[randomIndex]);
            sequenced[i] = "ACGT"[randomIndex];
        } else {
            sequenced[i] = original[i];
        }
    }
    sequenced[len] = '\0'; // Null terminator for the string
}

// Function to calculate the similarity percentage between two sequences
float calculateSimilarity(const char *seq1, const char *seq2) {
    int len1 = strlen(seq1);
    int len2 = strlen(seq2);
    
    if (len1 != len2) {
        printf("Sequences must be of equal length to compare.\n");
        return -1.0;
    }
    
    int matches = 0;
    for (int i = 0; i < len1; i++) {
        if (seq1[i] == seq2[i]) {
            matches++;
        }
    }
    return (matches / (float)len1) * 100.0; // Return percentage
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    char originalSequence[MAX_LENGTH];
    char sequencedSequence[MAX_LENGTH];
    
    // Generate several random DNA sequences and simulate their sequencing
    printf("Simulating DNA Sequencing...\n");
    for (int i = 0; i < SEQUENCE_COUNT; i++) {
        int length = rand() % 100 + 50; // Random length between 50 and 150
        generateRandomDNA(originalSequence, length);
        
        printf("Original Sequence %d: %s\n", i + 1, originalSequence);
        
        // Simulate sequencing with a predefined error rate (10%)
        float errorRate = 0.1;
        simulateSequencing(originalSequence, sequencedSequence, errorRate);
        
        printf("Sequenced Sequence %d: %s\n", i + 1, sequencedSequence);
        
        // Calculate and display similarity
        float similarity = calculateSimilarity(originalSequence, sequencedSequence);
        if (similarity >= 0) {
            printf("Similarity Percentage: %.2f%%\n", similarity);
        }
        printf("\n");
    }
    
    return 0;
}