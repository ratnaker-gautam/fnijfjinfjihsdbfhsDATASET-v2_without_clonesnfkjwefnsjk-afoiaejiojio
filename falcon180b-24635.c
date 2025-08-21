//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALPHABET_SIZE 26

// Function to generate a random sequence of nucleotides
void generateRandomSequence(char *sequence) {
    int length = rand() % MAX_SEQUENCE_LENGTH + 1;
    for (int i = 0; i < length; i++) {
        sequence[i] = 'A' + rand() % MAX_ALPHABET_SIZE;
    }
    sequence[length] = '\0';
}

// Function to print a nucleotide sequence
void printSequence(char *sequence) {
    printf("Sequence: %s\n", sequence);
}

// Function to simulate genome sequencing
void simulateGenomeSequencing(char *genome, char *sequence) {
    int length = strlen(genome);
    int startingIndex = rand() % length;
    int readLength = rand() % MAX_SEQUENCE_LENGTH + 1;
    int overlap = rand() % readLength;
    int endIndex = startingIndex + readLength - overlap;
    if (endIndex > length) {
        endIndex = length;
    }
    for (int i = 0; i < readLength; i++) {
        sequence[i] = genome[startingIndex + i];
    }
    sequence[readLength] = '\0';
}

int main() {
    srand(time(NULL));

    char genome[MAX_SEQUENCE_LENGTH];
    generateRandomSequence(genome);

    printf("Genome:\n");
    printSequence(genome);

    char sequence[MAX_SEQUENCE_LENGTH];
    for (int i = 0; i < 10; i++) {
        simulateGenomeSequencing(genome, sequence);
        printf("Read %d:\n", i + 1);
        printSequence(sequence);
    }

    return 0;
}