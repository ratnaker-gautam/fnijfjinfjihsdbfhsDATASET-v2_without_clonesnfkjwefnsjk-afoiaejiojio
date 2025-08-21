//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000

// Function to generate a random DNA sequence
void generateRandomSequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = 'A' + rand() % 4; // A, C, G, or T
    }
    sequence[length] = '\0';
}

// Function to print a DNA sequence
void printSequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        printf("%c", sequence[i]);
    }
    printf("\n");
}

// Function to reverse a DNA sequence
void reverseSequence(char* sequence, int length) {
    for (int i = 0; i < length / 2; i++) {
        char temp = sequence[i];
        sequence[i] = sequence[length - i - 1];
        sequence[length - i - 1] = temp;
    }
}

// Function to compare two DNA sequences
int compareSequences(char* seq1, char* seq2, int length) {
    for (int i = 0; i < length; i++) {
        if (seq1[i]!= seq2[i]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));

    // Generate two random DNA sequences
    char sequence1[MAX_SEQUENCE_LENGTH], sequence2[MAX_SEQUENCE_LENGTH];
    generateRandomSequence(sequence1, MAX_SEQUENCE_LENGTH);
    generateRandomSequence(sequence2, MAX_SEQUENCE_LENGTH);

    // Print the original sequences
    printf("Sequence 1: ");
    printSequence(sequence1, MAX_SEQUENCE_LENGTH);
    printf("Sequence 2: ");
    printSequence(sequence2, MAX_SEQUENCE_LENGTH);

    // Reverse one of the sequences
    reverseSequence(sequence2, MAX_SEQUENCE_LENGTH);

    // Print the reversed sequence
    printf("Reversed sequence: ");
    printSequence(sequence2, MAX_SEQUENCE_LENGTH);

    // Compare the original and reversed sequences
    if (compareSequences(sequence1, sequence2, MAX_SEQUENCE_LENGTH)) {
        printf("The sequences are the same.\n");
    } else {
        printf("The sequences are different.\n");
    }

    return 0;
}