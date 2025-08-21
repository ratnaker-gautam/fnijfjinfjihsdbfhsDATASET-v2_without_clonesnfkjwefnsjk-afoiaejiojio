//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALPHABET_SIZE 26

// Function to generate a random DNA sequence of given length
void generateRandomSequence(char* sequence, int length) {
    const char alphabet[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = alphabet[rand() % strlen(alphabet)];
    }
    sequence[length] = '\0';
}

// Function to print a DNA sequence
void printSequence(const char* sequence) {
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

// Function to compare two DNA sequences for equality
int compareSequences(const char* seq1, const char* seq2) {
    int length = strlen(seq1);
    if (length!= strlen(seq2)) {
        return 0;
    }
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
    char sequence1[MAX_SEQUENCE_LENGTH];
    char sequence2[MAX_SEQUENCE_LENGTH];
    generateRandomSequence(sequence1, rand() % MAX_SEQUENCE_LENGTH + 1);
    generateRandomSequence(sequence2, rand() % MAX_SEQUENCE_LENGTH + 1);

    // Print the original sequences
    printf("Original Sequences:\n");
    printSequence(sequence1);
    printSequence(sequence2);

    // Reverse one of the sequences
    reverseSequence(sequence2);

    // Print the reversed sequence
    printf("Reversed Sequence:\n");
    printSequence(sequence2);

    // Check if the sequences are equal
    if (compareSequences(sequence1, sequence2)) {
        printf("The sequences are equal.\n");
    } else {
        printf("The sequences are not equal.\n");
    }

    return 0;
}