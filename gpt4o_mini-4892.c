//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1000
#define NUM_SEQUENCES 5
#define SEQ_LENGTH 100

const char nucleotides[] = "ACGT";

// Function prototypes
void generateRandomSequence(char *sequence, int length);
void printSequences(char sequences[NUM_SEQUENCES][SEQ_LENGTH]);
void writeToFile(char sequences[NUM_SEQUENCES][SEQ_LENGTH], const char *filename);

int main() {
    char sequences[NUM_SEQUENCES][SEQ_LENGTH];
    
    srand(time(NULL));
    
    // Generate random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generateRandomSequence(sequences[i], SEQ_LENGTH - 1); // leave space for null terminator
        sequences[i][SEQ_LENGTH - 1] = '\0'; // null-terminate the sequence
    }

    // Print generated sequences
    printSequences(sequences);
    
    // Write sequences to output file
    writeToFile(sequences, "sequences.txt");

    printf("Sequences written to sequences.txt\n");
    
    return 0;
}

void generateRandomSequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4]; // Randomly choose A, C, G, or T
    }
}

void printSequences(char sequences[NUM_SEQUENCES][SEQ_LENGTH]) {
    printf("Generated Genome Sequences:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

void writeToFile(char sequences[NUM_SEQUENCES][SEQ_LENGTH], const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < NUM_SEQUENCES; i++) {
        fprintf(file, "%s\n", sequences[i]);
    }

    fclose(file);
}