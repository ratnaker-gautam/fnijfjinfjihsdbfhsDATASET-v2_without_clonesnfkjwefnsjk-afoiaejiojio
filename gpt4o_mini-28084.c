//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define NUM_SEQUENCES 5

const char* nucleotides = "ACGT";

// Function to generate a random DNA sequence of given length
void generateRandomDNA(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4]; // Randomly select A, C, G or T
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to calculate GC content and frequency of nucleotides
void analyzeSequence(const char *sequence, int length) {
    int gcCount = 0;
    int freq[4] = {0}; // A, C, G, T counts

    for (int i = 0; i < length; i++) {
        switch (sequence[i]) {
            case 'A': freq[0]++; break;
            case 'C': freq[1]++; gcCount++; break;
            case 'G': freq[2]++; gcCount++; break;
            case 'T': freq[3]++; break;
        }
    }

    double gcContent = (double)gcCount / length * 100;

    printf("Sequence: %s\n", sequence);
    printf("Length: %d\n", length);
    printf("GC Content: %.2f%%\n", gcContent);
    printf("A: %d, C: %d, G: %d, T: %d\n\n", freq[0], freq[1], freq[2], freq[3]);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char sequence[MAX_GENOME_LENGTH + 1]; // +1 for null-terminator
    int lengths[NUM_SEQUENCES] = {50, 100, 200, 300, 500}; // Various lengths for sequences

    printf("Genome Sequencing Simulator\n");
    printf("============================\n");

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int length = lengths[i];
        generateRandomDNA(sequence, length);
        analyzeSequence(sequence, length);
    }

    return 0;
}