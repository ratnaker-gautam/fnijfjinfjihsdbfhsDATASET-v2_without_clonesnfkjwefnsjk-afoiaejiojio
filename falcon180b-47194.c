//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_READ_LENGTH 100
#define MAX_READS 1000

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
} Sequence;

typedef struct {
    char name[20];
    Sequence sequence;
} Genome;

typedef struct {
    char name[20];
    char sequence[MAX_READ_LENGTH];
    int length;
} Read;

void generateSequence(Sequence* sequence) {
    for (int i = 0; i < sequence->length; i++) {
        sequence->sequence[i] = (char) ('A' + rand() % 26);
    }
}

void generateReads(Read* reads, Genome* genome, int numReads) {
    for (int i = 0; i < numReads; i++) {
        int readLength = rand() % MAX_READ_LENGTH + 1;
        int startPosition = rand() % genome->sequence.length;
        int endPosition = startPosition + readLength - 1;
        if (endPosition >= genome->sequence.length) {
            endPosition = genome->sequence.length - 1;
        }
        strncpy(reads[i].sequence, genome->sequence.sequence + startPosition, readLength);
        reads[i].length = readLength;
    }
}

void printSequence(Sequence* sequence) {
    printf("Sequence: %s\n", sequence->sequence);
    printf("Length: %d\n", sequence->length);
}

void printReads(Read* reads, int numReads) {
    printf("Reads:\n");
    for (int i = 0; i < numReads; i++) {
        printf("Name: %s\n", reads[i].name);
        printf("Sequence: %s\n", reads[i].sequence);
        printf("Length: %d\n", reads[i].length);
    }
}

int main() {
    srand(time(NULL));

    Genome genome;
    genome.sequence.length = rand() % MAX_SEQUENCE_LENGTH + 1;
    generateSequence(&genome.sequence);

    Read reads[MAX_READS];
    int numReads = rand() % MAX_READS + 1;
    generateReads(reads, &genome, numReads);

    printSequence(&genome.sequence);
    printReads(reads, numReads);

    return 0;
}