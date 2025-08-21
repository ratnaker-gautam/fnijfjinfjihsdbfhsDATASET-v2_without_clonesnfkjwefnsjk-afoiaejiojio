//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 10

const char nucleotides[4] = {'A', 'C', 'G', 'T'};

// Function to generate a random nucleotide sequence
void generateRandomSequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate sequencing reads from a genome sequence
void simulateSequencingReads(char *genome, int genomeLength, int readLength, char reads[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH]) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int start = rand() % (genomeLength - readLength + 1);
        strncpy(reads[i], genome + start, readLength);
        reads[i][readLength] = '\0'; // Null-terminate the read
    }
}

// Function to display the generated sequences
void displaySequences(char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH], const char *label) {
    printf("%s:\n", label);
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Read %2d: %s\n", i + 1, sequences[i]);
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    
    char genome[MAX_SEQUENCE_LENGTH];
    char reads[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH];

    // Generate a random genome sequence
    int genomeLength = rand() % (MAX_SEQUENCE_LENGTH - 100) + 100; // Length between 100 and MAX_SEQUENCE_LENGTH
    generateRandomSequence(genome, genomeLength);

    // Display the generated genome sequence
    printf("Generated Genome Sequence:\n");
    printf("%s\n", genome);

    // Simulate sequencing reads
    int readLength = 50; // Fixed read length
    simulateSequencingReads(genome, genomeLength, readLength, reads);

    // Display the sequenced reads
    displaySequences(reads, "Simulated Sequencing Reads");

    // Additional example: reverse complement of the genome
    char reverseComplement[MAX_SEQUENCE_LENGTH];
    for (int i = 0; i < genomeLength; i++) {
        switch (genome[genomeLength - 1 - i]) {
            case 'A': reverseComplement[i] = 'T'; break;
            case 'T': reverseComplement[i] = 'A'; break;
            case 'C': reverseComplement[i] = 'G'; break;
            case 'G': reverseComplement[i] = 'C'; break;
        }
    }
    reverseComplement[genomeLength] = '\0'; // Null-terminate the reverse complement

    // Display the reverse complement
    printf("Reverse Complement of the Genome Sequence:\n");
    printf("%s\n", reverseComplement);

    return 0;
}