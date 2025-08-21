//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALPHABET_SIZE 26

// Function to generate a random DNA sequence
void generateSequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        int randomIndex = rand() % MAX_ALPHABET_SIZE;
        sequence[i] = 'A' + randomIndex;
    }
    sequence[length] = '\0';
}

// Function to print a DNA sequence
void printSequence(char* sequence) {
    printf("%s\n", sequence);
}

// Function to reverse a DNA sequence
void reverseSequence(char* sequence) {
    int length = strlen(sequence);
    for (int i = 0; i < length / 2; i++) {
        char temp = sequence[i];
        sequence[i] = sequence[length - i - 1];
        sequence[length - i - 1] = temp;
    }
}

// Function to compare two DNA sequences
int compareSequences(char* sequence1, char* sequence2) {
    int length = strlen(sequence1);
    for (int i = 0; i < length; i++) {
        if (sequence1[i]!= sequence2[i]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));

    // Generate two random DNA sequences
    char sequence1[MAX_SEQUENCE_LENGTH];
    char sequence2[MAX_SEQUENCE_LENGTH];
    generateSequence(sequence1, MAX_SEQUENCE_LENGTH);
    generateSequence(sequence2, MAX_SEQUENCE_LENGTH);

    // Print the original sequences
    printf("Original sequences:\n");
    printSequence(sequence1);
    printSequence(sequence2);

    // Reverse one of the sequences
    reverseSequence(sequence2);

    // Print the reversed sequence
    printf("Reversed sequence:\n");
    printSequence(sequence2);

    // Compare the original and reversed sequences
    if (compareSequences(sequence1, sequence2)) {
        printf("The sequences are identical.\n");
    } else {
        printf("The sequences are different.\n");
    }

    return 0;
}