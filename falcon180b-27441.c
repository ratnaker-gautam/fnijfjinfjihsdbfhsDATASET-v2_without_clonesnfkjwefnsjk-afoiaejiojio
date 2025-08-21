//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 100

// Function to generate a random DNA sequence
void generate_sequence(char* sequence) {
    int i;
    for (i = 0; i < MAX_SEQUENCE_LENGTH; i++) {
        sequence[i] = 'A' + rand() % 4; // A, C, G or T
    }
    sequence[MAX_SEQUENCE_LENGTH] = '\0'; // Add null terminator
}

// Function to print a DNA sequence
void print_sequence(char* sequence) {
    printf("%s\n", sequence);
}

// Function to reverse a DNA sequence
void reverse_sequence(char* sequence) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(sequence) - 1; i < j; i++, j--) {
        temp = sequence[i];
        sequence[i] = sequence[j];
        sequence[j] = temp;
    }
}

// Function to compare two DNA sequences
int compare_sequences(char* seq1, char* seq2) {
    int i;
    for (i = 0; i < MAX_SEQUENCE_LENGTH; i++) {
        if (seq1[i]!= seq2[i]) {
            return 0; // Sequences are not equal
        }
    }
    return 1; // Sequences are equal
}

int main() {
    srand(time(NULL)); // Seed random number generator with current time

    char sequence1[MAX_SEQUENCE_LENGTH + 1];
    char sequence2[MAX_SEQUENCE_LENGTH + 1];

    // Generate two random DNA sequences
    generate_sequence(sequence1);
    generate_sequence(sequence2);

    // Print original sequences
    printf("Sequence 1: ");
    print_sequence(sequence1);
    printf("Sequence 2: ");
    print_sequence(sequence2);

    // Reverse one of the sequences
    reverse_sequence(sequence2);

    // Compare original and reversed sequences
    if (compare_sequences(sequence1, sequence2)) {
        printf("Sequences are the same.\n");
    } else {
        printf("Sequences are different.\n");
    }

    // Reverse the other sequence and compare again
    reverse_sequence(sequence1);
    if (compare_sequences(sequence1, sequence2)) {
        printf("Sequences are the same in reverse complement.\n");
    } else {
        printf("Sequences are different in reverse complement.\n");
    }

    return 0;
}