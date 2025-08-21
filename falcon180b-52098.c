//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 10000
#define MAX_READ_LENGTH 50
#define NUM_READS 100

typedef struct {
    char *sequence;
    int length;
} Sequence;

typedef struct {
    int start;
    int end;
} Read;

Sequence generateRandomSequence(int length) {
    Sequence seq = {0};
    seq.sequence = malloc(length + 1);
    if (seq.sequence == NULL) {
        printf("Error: Failed to allocate memory.\n");
        exit(1);
    }
    for (int i = 0; i < length; i++) {
        seq.sequence[i] = rand() % 4;
    }
    seq.sequence[length] = '\0';
    seq.length = length;
    return seq;
}

Read generateRandomRead(Sequence genome, int readLength) {
    Read read = {0};
    int start = rand() % genome.length;
    int end = start + readLength - 1;
    if (end >= genome.length) {
        end = genome.length - 1;
    }
    read.start = start;
    read.end = end;
    return read;
}

void printSequence(Sequence seq) {
    for (int i = 0; i < seq.length; i++) {
        printf("%c", seq.sequence[i]);
    }
    printf("\n");
}

void printRead(Read read, Sequence genome) {
    int start = read.start;
    int end = read.end;
    printf("Read %d: ", read.start);
    for (int i = start; i <= end; i++) {
        printf("%c", genome.sequence[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Sequence genome = generateRandomSequence(MAX_SEQUENCE_LENGTH);
    printf("Genome:\n");
    printSequence(genome);

    Read *reads = malloc(NUM_READS * sizeof(Read));
    for (int i = 0; i < NUM_READS; i++) {
        reads[i] = generateRandomRead(genome, MAX_READ_LENGTH);
        printf("Read %d:\n", i);
        printRead(reads[i], genome);
    }

    free(genome.sequence);
    free(reads);
    return 0;
}