//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 10
#define MAX_ERROR_RATE 0.1

const char nucleotides[] = "ACGT";

void generateRandomSequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // null terminate the string
}

void introduceErrors(char *sequence, double errorRate) {
    int length = strlen(sequence);
    int numErrors = length * errorRate;
    
    for (int i = 0; i < numErrors; i++) {
        int index = rand() % length;
        char original = sequence[index];
        
        // Change to a different nucleotide
        char newNucleotide;
        do {
            newNucleotide = nucleotides[rand() % 4];
        } while (newNucleotide == original);
        
        sequence[index] = newNucleotide; // introduce an error
    }
}

void displaySequence(const char *label, const char *sequence) {
    printf("%s: %s\n", label, sequence);
}

void simulateSequencing() {
    char originalSequence[SEQUENCE_LENGTH + 1];
    char sequencedWithErrors[SEQUENCE_LENGTH + 1];

    srand(time(NULL)); // seed for random number generation
    printf("Generating %d random sequences...\n", NUM_SEQUENCES);
    
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generateRandomSequence(originalSequence, SEQUENCE_LENGTH);
        strcpy(sequencedWithErrors, originalSequence);
        
        double errorRate = ((double)rand() / RAND_MAX) * MAX_ERROR_RATE;
        introduceErrors(sequencedWithErrors, errorRate);
        
        displaySequence("Original Sequence", originalSequence);
        displaySequence("Sequenced with Errors", sequencedWithErrors);
        printf("\n");
    }
}

int main() {
    simulateSequencing();
    return 0;
}