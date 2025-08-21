//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALPHABET_SIZE 26

// Function to generate a random DNA sequence
void generate_sequence(char* sequence, int length) {
    int i;
    for (i = 0; i < length; i++) {
        sequence[i] = 'A' + rand() % MAX_ALPHABET_SIZE;
    }
    sequence[length] = '\0';
}

// Function to print a DNA sequence
void print_sequence(char* sequence) {
    printf("%s\n", sequence);
}

// Function to compare two DNA sequences
int compare_sequences(char* seq1, char* seq2) {
    int i, j, matches = 0;
    for (i = 0, j = 0; i < strlen(seq1) && j < strlen(seq2); i++, j++) {
        if (seq1[i] == seq2[j]) {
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
    generate_sequence(sequence1, rand() % MAX_SEQUENCE_LENGTH + 1);
    generate_sequence(sequence2, rand() % MAX_SEQUENCE_LENGTH + 1);

    // Print the original sequences
    printf("Original Sequences:\n");
    print_sequence(sequence1);
    print_sequence(sequence2);

    // Shuffle the sequences
    int i, j;
    for (i = 0; i < strlen(sequence1); i++) {
        j = rand() % strlen(sequence1);
        char temp = sequence1[i];
        sequence1[i] = sequence1[j];
        sequence1[j] = temp;
    }
    for (i = 0; i < strlen(sequence2); i++) {
        j = rand() % strlen(sequence2);
        char temp = sequence2[i];
        sequence2[i] = sequence2[j];
        sequence2[j] = temp;
    }

    // Print the shuffled sequences
    printf("\nShuffled Sequences:\n");
    print_sequence(sequence1);
    print_sequence(sequence2);

    // Compare the shuffled sequences
    int matches = compare_sequences(sequence1, sequence2);
    printf("\nNumber of matches: %d\n", matches);

    return 0;
}