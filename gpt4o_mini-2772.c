//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQ_LENGTH 1000
#define NUM_SEQUENCES 10

char nucleotides[] = {'A', 'T', 'C', 'G'};

void generateRandomSequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

void mutateSequence(char *sequence) {
    int position = rand() % strlen(sequence);
    char original_nucleotide = sequence[position];
    
    // Mutate only if the nucleotide is not the same
    char new_nucleotide;
    do {
        new_nucleotide = nucleotides[rand() % 4];
    } while (new_nucleotide == original_nucleotide);
    
    sequence[position] = new_nucleotide;
}

void printSequence(const char *name, const char *sequence) {
    printf("%s: %s\n", name, sequence);
}

void simulateGenomeSequencing() {
    char sequences[NUM_SEQUENCES][MAX_SEQ_LENGTH + 1];
    char sequenceNames[NUM_SEQUENCES][20];

    srand(time(NULL));

    // Generate random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        snprintf(sequenceNames[i], sizeof(sequenceNames[i]), "Seq_%d", i + 1);
        generateRandomSequence(sequences[i], rand() % (MAX_SEQ_LENGTH + 1));
        printSequence(sequenceNames[i], sequences[i]);
    }

    printf("\n--- Mutating Sequences ---\n");
    
    // Mutate sequences randomly and print them
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        mutateSequence(sequences[i]);
        printSequence(sequenceNames[i], sequences[i]);
    }

    printf("\n--- Checking For Uniqueness ---\n");

    // Check for uniqueness of sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int isUnique = 1;
        for (int j = 0; j < NUM_SEQUENCES; j++) {
            if (i != j && strcmp(sequences[i], sequences[j]) == 0) {
                isUnique = 0;
                break;
            }
        }
        printf("%s is %s\n", sequenceNames[i], isUnique ? "unique" : "not unique");
    }
}

void shapeShiftSimulation() {
    printf("Welcome to the Shape Shifting Genome Sequencer!\n");
    simulateGenomeSequencing();
    printf("Simulation Complete!\n");
}

int main() {
    shapeShiftSimulation();
    return 0;
}