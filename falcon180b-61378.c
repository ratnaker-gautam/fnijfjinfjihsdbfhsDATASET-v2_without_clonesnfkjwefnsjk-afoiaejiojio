//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_NUCLEOTIDES 4

// Function to generate a random nucleotide
char getRandomNucleotide() {
    char nucleotides[MAX_NUCLEOTIDES] = {'A', 'C', 'G', 'T'};
    return nucleotides[rand() % MAX_NUCLEOTIDES];
}

// Function to generate a random DNA sequence of given length
void generateRandomSequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = getRandomNucleotide();
    }
}

// Function to print a DNA sequence
void printSequence(char *sequence) {
    printf("%s\n", sequence);
}

// Recursive function to simulate genome sequencing
void simulateSequencing(char *sequence, int startIndex, int endIndex, int readLength) {
    if (readLength > endIndex - startIndex) {
        readLength = endIndex - startIndex;
    }

    // Generate a random sequence of given length
    char read[readLength];
    generateRandomSequence(read, readLength);

    // Print the read
    printf("Read %d: ", rand() % 1000);
    printSequence(read);
}

// Main function
int main() {
    srand(time(NULL));

    // Generate a random DNA sequence
    char sequence[MAX_SEQUENCE_LENGTH];
    generateRandomSequence(sequence, MAX_SEQUENCE_LENGTH);

    // Simulate genome sequencing with multiple reads
    for (int i = 0; i < 10; i++) {
        int startIndex = rand() % MAX_SEQUENCE_LENGTH;
        int endIndex = startIndex + rand() % (MAX_SEQUENCE_LENGTH - startIndex);
        int readLength = rand() % (endIndex - startIndex) + 1;
        simulateSequencing(sequence, startIndex, endIndex, readLength);
    }

    return 0;
}