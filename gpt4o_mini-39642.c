//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUMBER_OF_SEQUENCES 10
#define ALPHABET_SIZE 4 // A, T, C, G

const char nucleotides[ALPHABET_SIZE] = {'A', 'T', 'C', 'G'};

void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % ALPHABET_SIZE];
    }
    sequence[length] = '\0';  // Null terminate the string
}

void print_sequence(const char *sequence, int sequence_number) {
    printf("Sequence %d: %s\n", sequence_number, sequence);
}

int hamming_distance(const char *seq1, const char *seq2) {
    int distance = 0;
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (seq1[i] != seq2[i]) {
            distance++;
        }
    }
    return distance;
}

void compare_sequences(char sequences[NUMBER_OF_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    printf("\nHamming distances between sequences:\n");
    for (int i = 0; i < NUMBER_OF_SEQUENCES; i++) {
        for (int j = i + 1; j < NUMBER_OF_SEQUENCES; j++) {
            int distance = hamming_distance(sequences[i], sequences[j]);
            printf("Distance between Sequence %d and Sequence %d: %d\n", i, j, distance);
        }
    }
}

int main() {
    char sequences[NUMBER_OF_SEQUENCES][SEQUENCE_LENGTH + 1];
    srand((unsigned int)time(NULL)); // Seed the random number generator

    for (int i = 0; i < NUMBER_OF_SEQUENCES; i++) {
        generate_random_sequence(sequences[i], SEQUENCE_LENGTH);
        print_sequence(sequences[i], i);
    }

    compare_sequences(sequences);

    // Adding a functionality to write sequences to a file
    FILE *file = fopen("sequences.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        return 1;
    }

    fprintf(file, "Generated DNA Sequences:\n");
    for (int i = 0; i < NUMBER_OF_SEQUENCES; i++) {
        fprintf(file, "%s\n", sequences[i]);
    }

    fclose(file);
    printf("\nSequences written to sequences.txt\n");

    return 0;
}