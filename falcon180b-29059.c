//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of nucleotides in the genome
#define GENOME_LENGTH 1000000

// Define the number of nucleotides to display per line
#define DISPLAY_LENGTH 50

// Define the nucleotides
char nucleotides[] = {'A', 'C', 'G', 'T'};

// Function to generate a random nucleotide
char generateNucleotide() {
    return nucleotides[rand() % 4];
}

// Function to generate a random genome
void generateGenome(char* genome) {
    for (int i = 0; i < GENOME_LENGTH; i++) {
        genome[i] = generateNucleotide();
    }
}

// Function to print the genome
void printGenome(char* genome) {
    for (int i = 0; i < GENOME_LENGTH; i++) {
        if ((i + 1) % DISPLAY_LENGTH == 0) {
            printf("\n");
        }
        printf("%c", genome[i]);
    }
    printf("\n");
}

// Function to simulate the sequencing process
void simulateSequencing(char* genome) {
    srand(time(NULL));
    int numSequences = rand() % 100 + 1;
    printf("Sequencing %d sequences...\n", numSequences);
    for (int i = 0; i < numSequences; i++) {
        int startIndex = rand() % GENOME_LENGTH;
        int sequenceLength = rand() % (GENOME_LENGTH - startIndex) + 1;
        char sequence[sequenceLength + 1];
        strncpy(sequence, genome + startIndex, sequenceLength);
        sequence[sequenceLength] = '\0';
        printf("Sequence %d: %s\n", i + 1, sequence);
    }
}

int main() {
    char genome[GENOME_LENGTH + 1];
    generateGenome(genome);
    printGenome(genome);
    simulateSequencing(genome);
    return 0;
}