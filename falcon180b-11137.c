//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 1000000
#define MAX_ALPHABET_SIZE 26

// Function to generate a random DNA sequence of given length
void generateSequence(char* sequence, int length) {
    const char alphabet[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = alphabet[rand() % strlen(alphabet)];
    }
    sequence[length] = '\0';
}

// Function to print a DNA sequence
void printSequence(char* sequence) {
    printf("%s\n", sequence);
}

// Function to reverse a DNA sequence
void reverseSequence(char* sequence) {
    char* start = sequence;
    char* end = sequence + strlen(sequence) - 1;
    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

// Function to compare two DNA sequences for similarity
int compareSequences(char* seq1, char* seq2) {
    int matches = 0;
    for (int i = 0; i < strlen(seq1); i++) {
        if (seq1[i] == seq2[i]) {
            matches++;
        }
    }
    return matches;
}

int main() {
    srand(time(NULL));

    // Generate two random DNA sequences
    char sequence1[MAX_SEQUENCE_LENGTH];
    char sequence2[MAX_SEQUENCE_LENGTH];
    generateSequence(sequence1, rand() % MAX_SEQUENCE_LENGTH + 1);
    generateSequence(sequence2, rand() % MAX_SEQUENCE_LENGTH + 1);

    // Print the original sequences
    printf("Sequence 1:\n");
    printSequence(sequence1);
    printf("Sequence 2:\n");
    printSequence(sequence2);

    // Reverse one of the sequences
    reverseSequence(sequence1);

    // Compare the original and reversed sequences for similarity
    int similarity = compareSequences(sequence1, sequence2);
    printf("Similarity between Sequence 1 and Sequence 2: %d%%\n", similarity * 100);

    // Compare the original and reversed sequences for similarity
    similarity = compareSequences(sequence1, sequence2);
    printf("Similarity between Sequence 1 (reversed) and Sequence 2: %d%%\n", similarity * 100);

    return 0;
}