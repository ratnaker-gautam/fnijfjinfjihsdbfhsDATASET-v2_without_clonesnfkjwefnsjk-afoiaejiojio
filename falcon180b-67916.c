//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_NUCLEOTIDES 4

typedef struct {
    int length;
    char sequence[MAX_SEQUENCE_LENGTH];
} Genome;

void generateSequence(Genome *genome) {
    int i;
    for (i = 0; i < genome->length; i++) {
        int nucleotide = rand() % MAX_NUCLEOTIDES;
        switch (nucleotide) {
            case 0:
                genome->sequence[i] = 'A';
                break;
            case 1:
                genome->sequence[i] = 'C';
                break;
            case 2:
                genome->sequence[i] = 'G';
                break;
            case 3:
                genome->sequence[i] = 'T';
                break;
            default:
                break;
        }
    }
}

void printSequence(Genome *genome) {
    int i;
    for (i = 0; i < genome->length; i++) {
        printf("%c", genome->sequence[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Genome genome;
    int length = rand() % 1000 + 1;
    genome.length = length;
    generateSequence(&genome);

    printf("Generated genome of length %d:\n", length);
    printSequence(&genome);

    return 0;
}