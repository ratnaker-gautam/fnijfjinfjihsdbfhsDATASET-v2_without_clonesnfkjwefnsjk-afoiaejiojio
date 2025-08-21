//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_READS 10
#define SEQ_LENGTH 50
#define ALPHABET_SIZE 4
#define NUM_NUCLEOTIDES_PER_READ 25
#define ERROR_RATE 0.02

typedef struct {
    char sequence[SEQ_LENGTH];
} Read;

typedef struct {
    char base;
    int count;
} Nucleotide;

void initializeReads(Read reads[NUM_READS]) {
    for (int i = 0; i < NUM_READS; i++) {
        readSeqRandomly(&(reads[i].sequence), NUM_NUCLEOTIDES_PER_READ, ALPHABET_SIZE, ERROR_RATE);
    }
}

void readSeqRandomly(char* sequence, int numNucleotides, int alphabetSize, double errorRate) {
    for (int i = 0; i < numNucleotides; i++) {
        int randomBaseIndex = rand() % alphabetSize;
        sequence[i] = (char)(randomBaseIndex + 'A');
        if (rand() % 1000 < errorRate * 1000) {
            sequence[i] = (char)(randomBaseIndex + 'A' + ((rand() % 2) * 2 - 1));
        }
    }
}

void initializeNucleotideArray(Nucleotide nucleotides[ALPHABET_SIZE]) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        nucleotides[i].base = (char)(i + 'A');
        nucleotides[i].count = 0;
    }
}

void processReads(Read reads[NUM_READS], Nucleotide nucleotides[ALPHABET_SIZE]) {
    for (int i = 0; i < NUM_READS; i++) {
        for (int j = 0; j < strlen(reads[i].sequence); j++) {
            int baseIndex = reads[i].sequence[j] - 'A';
            nucleotides[baseIndex].count++;
        }
    }
}

void printResults(Nucleotide nucleotides[ALPHABET_SIZE]) {
    printf("Nucleotide counts:\n");
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        printf("%c: %d\n", nucleotides[i].base, nucleotides[i].count);
    }
}

int main() {
    srand(time(NULL));

    Read reads[NUM_READS];
    Nucleotide nucleotides[ALPHABET_SIZE];

    initializeReads(reads);
    initializeNucleotideArray(nucleotides);

    processReads(reads, nucleotides);
    printResults(nucleotides);

    return 0;
}