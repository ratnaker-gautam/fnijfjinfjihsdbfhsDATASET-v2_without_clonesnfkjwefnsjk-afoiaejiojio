//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_NUCLIETIDE_TYPES 4

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
} Sequence;

typedef struct {
    char nucleotides[MAX_NUCLIETIDE_TYPES];
    int count;
} NucleotideFrequency;

Sequence generateRandomSequence(int length) {
    Sequence sequence = {0};
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        int randomIndex = rand() % MAX_NUCLIETIDE_TYPES;
        sequence.sequence[i] = "ACGT"[randomIndex];
    }
    sequence.length = length;
    return sequence;
}

NucleotideFrequency countNucleotides(Sequence sequence) {
    NucleotideFrequency frequency = {0};
    for (int i = 0; i < sequence.length; i++) {
        int index = sequence.sequence[i] - 'A';
        frequency.nucleotides[index]++;
    }
    return frequency;
}

void printSequence(Sequence sequence) {
    printf("Sequence: %s\n", sequence.sequence);
    printf("Length: %d\n", sequence.length);
}

void printNucleotideFrequency(NucleotideFrequency frequency) {
    printf("A: %d\n", frequency.nucleotides[0]);
    printf("C: %d\n", frequency.nucleotides[1]);
    printf("G: %d\n", frequency.nucleotides[2]);
    printf("T: %d\n", frequency.nucleotides[3]);
}

int main() {
    int length = 100;
    Sequence sequence = generateRandomSequence(length);
    NucleotideFrequency frequency = countNucleotides(sequence);
    printSequence(sequence);
    printNucleotideFrequency(frequency);
    return 0;
}