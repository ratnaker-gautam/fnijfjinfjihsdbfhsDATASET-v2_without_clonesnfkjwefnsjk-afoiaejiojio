//GEMINI-pro DATASET v1.0 Category: Genome Sequencing Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define GENOME_SIZE 1000000000  // 1 billion nucleotides
#define BASE_PAIRS "ACGT"
#define BASE_PAIRS_COUNT 4

// Function prototypes
void initializeGenome(char genome[]);
void printGenome(char genome[]);
void simulateSequencing(char genome[], char reads[][100]);
void printReads(char reads[][100]);

int main() {
    // Set random seed
    srand(time(NULL));

    // Initialize genome
    char genome[GENOME_SIZE];
    initializeGenome(genome);

    // Print initial genome
    printf("Initial genome:\n");
    printGenome(genome);

    // Simulate sequencing
    char reads[10000][100]; // Assume 10,000 reads, each up to 100 nucleotides long
    simulateSequencing(genome, reads);

    // Print reads
    printf("\nSequencing reads:\n");
    printReads(reads);

    return 0;
}

void initializeGenome(char genome[]) {
    for (int i = 0; i < GENOME_SIZE; i++) {
        genome[i] = BASE_PAIRS[rand() % BASE_PAIRS_COUNT];
    }
}

void printGenome(char genome[]) {
    for (int i = 0; i < GENOME_SIZE; i++) {
        printf("%c", genome[i]);
        if ((i + 1) % 100 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

void simulateSequencing(char genome[], char reads[][100]) {
    // Randomly select start and end positions for each read
    for (int i = 0; i < 10000; i++) {
        int start = rand() % GENOME_SIZE;
        int end = start + rand() % 100;
        if (end > GENOME_SIZE) {
            end = GENOME_SIZE;
        }

        // Copy the selected nucleotides into the read
        for (int j = start; j < end; j++) {
            reads[i][j - start] = genome[j];
        }
        reads[i][end - start] = '\0';  // Null-terminate the string
    }
}

void printReads(char reads[][100]) {
    for (int i = 0; i < 10000; i++) {
        printf("Read %d: %s\n", i + 1, reads[i]);
    }
}