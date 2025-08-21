//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALPHABET_SIZE 26

// Function to generate a random DNA sequence of given length
void generate_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = 'A' + rand() % MAX_ALPHABET_SIZE;
    }
    sequence[length] = '\0';
}

// Function to print a DNA sequence
void print_sequence(char* sequence) {
    printf("%s\n", sequence);
}

// Function to compare two DNA sequences for similarity
int compare_sequences(char* seq1, char* seq2) {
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
    generate_sequence(sequence1, rand() % MAX_SEQUENCE_LENGTH + 1);
    generate_sequence(sequence2, rand() % MAX_SEQUENCE_LENGTH + 1);

    // Print the original sequences
    printf("Original Sequence 1:\n");
    print_sequence(sequence1);
    printf("Original Sequence 2:\n");
    print_sequence(sequence2);

    // Mutate the second sequence
    int mutation_count = rand() % 10 + 1;
    for (int i = 0; i < mutation_count; i++) {
        int index = rand() % strlen(sequence2);
        sequence2[index] = 'A' + rand() % MAX_ALPHABET_SIZE;
    }

    // Print the mutated sequence
    printf("Mutated Sequence:\n");
    print_sequence(sequence2);

    // Compare the original and mutated sequences for similarity
    int similarity = compare_sequences(sequence1, sequence2);
    printf("Similarity between original and mutated sequences: %d%%\n", similarity * 100 / strlen(sequence1));

    return 0;
}