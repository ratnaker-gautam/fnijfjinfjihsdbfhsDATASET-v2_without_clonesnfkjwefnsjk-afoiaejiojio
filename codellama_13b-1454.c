//Code Llama-13B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_LENGTH 100000
#define MAX_ERRORS 1000
#define MAX_N 4
#define MIN_N 1

// Structures
typedef struct {
    char base;
    int count;
} BaseCount;

typedef struct {
    char sequence[MAX_LENGTH];
    int length;
} DNA;

// Functions
bool isValidBase(char base) {
    return (base == 'A' || base == 'C' || base == 'G' || base == 'T');
}

void generateSequence(DNA* dna, int length, int n) {
    for (int i = 0; i < length; i++) {
        dna->sequence[i] = 'A' + rand() % 4;
    }
    dna->length = length;
}

void printSequence(DNA* dna) {
    for (int i = 0; i < dna->length; i++) {
        printf("%c", dna->sequence[i]);
    }
    printf("\n");
}

void countBases(DNA* dna, BaseCount* baseCount) {
    for (int i = 0; i < MAX_N; i++) {
        baseCount[i].count = 0;
    }
    for (int i = 0; i < dna->length; i++) {
        char base = dna->sequence[i];
        if (isValidBase(base)) {
            baseCount[base - 'A'].count++;
        }
    }
}

void simulateSequencing(DNA* dna, int errorRate, int n) {
    int errors = (int)(errorRate * dna->length);
    int index = 0;
    for (int i = 0; i < dna->length; i++) {
        if (rand() % 100 < errorRate) {
            char base = dna->sequence[i];
            if (base == 'A') {
                base = 'C';
            } else if (base == 'C') {
                base = 'G';
            } else if (base == 'G') {
                base = 'T';
            } else {
                base = 'A';
            }
            dna->sequence[i] = base;
        }
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create DNA structure
    DNA dna;

    // Generate random DNA sequence
    generateSequence(&dna, MAX_LENGTH, MAX_N);

    // Print original sequence
    printf("Original sequence:\n");
    printSequence(&dna);

    // Simulate sequencing with error rate
    simulateSequencing(&dna, 0.05, MAX_N);

    // Print sequence with errors
    printf("Sequence with errors:\n");
    printSequence(&dna);

    // Count bases
    BaseCount baseCount[MAX_N];
    countBases(&dna, baseCount);

    // Print base counts
    printf("Base counts:\n");
    for (int i = 0; i < MAX_N; i++) {
        printf("%c: %d\n", 'A' + i, baseCount[i].count);
    }

    return 0;
}