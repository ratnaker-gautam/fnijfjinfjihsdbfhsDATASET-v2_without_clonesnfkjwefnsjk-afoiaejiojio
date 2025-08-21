//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000000 // maximum length of the genome sequence
#define MAX_READ_LENGTH 100 // maximum length of each read
#define NUM_READS 1000 // number of reads to generate

typedef struct {
    char *sequence; // the DNA sequence
    int length; // the length of the sequence
} Sequence;

Sequence generateRandomSequence(int length) {
    Sequence sequence = {0};
    sequence.length = length;
    sequence.sequence = malloc(length + 1); // allocate memory for the sequence and the null terminator
    if (sequence.sequence == NULL) {
        printf("Error: failed to allocate memory for the sequence.\n");
        exit(1);
    }
    for (int i = 0; i < length; i++) {
        sequence.sequence[i] = 'A' + rand() % 4; // randomly choose between A, C, G, or T
    }
    sequence.sequence[length] = '\0'; // add the null terminator
    return sequence;
}

void generateReads(Sequence genome, int readLength, int numReads, char **reads) {
    srand(time(NULL)); // seed the random number generator with the current time
    for (int i = 0; i < numReads; i++) {
        int startIndex = rand() % (genome.length - readLength);
        reads[i] = malloc(readLength + 1); // allocate memory for the read and the null terminator
        if (reads[i] == NULL) {
            printf("Error: failed to allocate memory for the read.\n");
            exit(1);
        }
        strncpy(reads[i], genome.sequence + startIndex, readLength); // copy the substring from the genome sequence
        reads[i][readLength] = '\0'; // add the null terminator
    }
}

void printSequence(char *sequence) {
    for (int i = 0; i < strlen(sequence); i++) {
        if (i % 80 == 0) {
            printf("\n");
        }
        printf("%c", sequence[i]);
    }
    printf("\n");
}

int main() {
    Sequence genome = generateRandomSequence(MAX_SEQUENCE_LENGTH);
    char **reads = malloc(NUM_READS * sizeof(char *)); // allocate memory for the reads
    generateReads(genome, MAX_READ_LENGTH, NUM_READS, reads);

    // print the genome sequence
    printf("Genome sequence:\n");
    printSequence(genome.sequence);

    // print the reads
    for (int i = 0; i < NUM_READS; i++) {
        printf("Read %d: ", i + 1);
        printSequence(reads[i]);
    }

    // clean up memory
    for (int i = 0; i < NUM_READS; i++) {
        free(reads[i]);
    }
    free(reads);
    free(genome.sequence);

    return 0;
}