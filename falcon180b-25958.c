//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define MAX_SEQUENCE_LENGTH 1000

// Function to generate a random DNA sequence
void generateSequence(char* sequence, int length) {
    const char bases[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = bases[rand() % 4];
    }
    sequence[length] = '\0';
}

// Function to compare two sequences and return the number of differences
int compareSequences(char* seq1, char* seq2) {
    int count = 0;
    for (int i = 0; i < strlen(seq1); i++) {
        if (seq1[i]!= seq2[i]) {
            count++;
        }
    }
    return count;
}

// Function to simulate DNA sequencing errors
void simulateErrors(char* sequence, int errorRate) {
    int length = strlen(sequence);
    for (int i = 0; i < length; i++) {
        if (rand() % 100 < errorRate) {
            switch (sequence[i]) {
                case 'A':
                    sequence[i] = 'C';
                    break;
                case 'C':
                    sequence[i] = 'G';
                    break;
                case 'G':
                    sequence[i] = 'A';
                    break;
                case 'T':
                    sequence[i] = 'A';
                    break;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    // Generate reference sequence
    char reference[MAX_SEQUENCE_LENGTH];
    generateSequence(reference, 100);
    printf("Reference sequence: %s\n", reference);

    // Simulate sequencing with errors
    char sequence1[MAX_SEQUENCE_LENGTH];
    strcpy(sequence1, reference);
    simulateErrors(sequence1, 1);
    printf("Sequencing result 1: %s\n", sequence1);

    // Simulate sequencing with errors
    char sequence2[MAX_SEQUENCE_LENGTH];
    strcpy(sequence2, reference);
    simulateErrors(sequence2, 5);
    printf("Sequencing result 2: %s\n", sequence2);

    // Compare results with reference sequence
    int diff1 = compareSequences(sequence1, reference);
    int diff2 = compareSequences(sequence2, reference);
    printf("Number of differences in sequencing result 1: %d\n", diff1);
    printf("Number of differences in sequencing result 2: %d\n", diff2);

    return 0;
}