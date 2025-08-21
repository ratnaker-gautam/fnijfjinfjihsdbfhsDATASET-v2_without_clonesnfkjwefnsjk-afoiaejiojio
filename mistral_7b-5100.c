//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BASES 4
#define LENGTH 100
#define READ_LENGTH 50
#define SEED_SIZE 10

typedef struct {
    char base;
    int count;
} BaseCount;

void readSeq(char *seq) {
    int i;
    for (i = 0; i < READ_LENGTH; i++) {
        seq[i] = rand() % BASES + 'A';
    }
    seq[i] = '\0';
}

void printSeq(char *seq) {
    int i;
    for (i = 0; i < strlen(seq); i++) {
        printf("%c", seq[i]);
    }
}

void countBases(char *seq, BaseCount bases[]) {
    int i, index;
    for (i = 0; i < strlen(seq); i++) {
        index = seq[i] - 'A';
        bases[index].count++;
    }
}

int main() {
    char genome[LENGTH];
    char read[READ_LENGTH];
    BaseCount bases[BASES];
    int i, j;

    srand(time(NULL));

    memset(genome, '\0', LENGTH);
    memset(read, '\0', READ_LENGTH);
    memset(bases, 0, sizeof(BaseCount) * BASES);

    readSeq(read);
    strncat(genome, read, READ_LENGTH);

    printf("Read sequence: ");
    printSeq(read);
    printf("\nGenome sequence: ");
    printSeq(genome);
    printf("\nBase count:\n");

    countBases(genome, bases);
    for (i = 0; i < BASES; i++) {
        printf("%c: %d\n", bases[i].base + 'A', bases[i].count);
    }

    // Generate random seeds for further reads
    char seeds[SEED_SIZE][READ_LENGTH];
    for (i = 0; i < SEED_SIZE; i++) {
        readSeq(seeds[i]);
        printf("Seed %d: %s\n", i + 1, seeds[i]);
    }

    return 0;
}