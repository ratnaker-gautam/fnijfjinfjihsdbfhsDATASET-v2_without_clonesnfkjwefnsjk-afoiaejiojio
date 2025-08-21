//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_NUM_SEQUENCES 100

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
} Sequence;

void generateSequence(Sequence *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence->sequence[i] = (char) ('A' + rand() % 4);
    }
    sequence->length = length;
}

void printSequence(Sequence sequence) {
    printf("Sequence: %s\n", sequence.sequence);
    printf("Length: %d\n", sequence.length);
}

void generateSequences(Sequence *sequences, int numSequences, int minLength, int maxLength) {
    srand(time(NULL));
    for (int i = 0; i < numSequences; i++) {
        int length = rand() % (maxLength - minLength + 1) + minLength;
        generateSequence(&sequences[i], length);
    }
}

void sortSequences(Sequence *sequences, int numSequences) {
    for (int i = 0; i < numSequences - 1; i++) {
        for (int j = i + 1; j < numSequences; j++) {
            if (sequences[i].length > sequences[j].length) {
                Sequence temp = sequences[i];
                sequences[i] = sequences[j];
                sequences[j] = temp;
            }
        }
    }
}

void printSequences(Sequence *sequences, int numSequences) {
    for (int i = 0; i < numSequences; i++) {
        printSequence(sequences[i]);
    }
}

int main() {
    Sequence sequences[MAX_NUM_SEQUENCES];
    int numSequences = rand() % MAX_NUM_SEQUENCES + 1;
    int minLength = rand() % MAX_SEQUENCE_LENGTH + 1;
    int maxLength = rand() % MAX_SEQUENCE_LENGTH + 1;

    generateSequences(sequences, numSequences, minLength, maxLength);
    sortSequences(sequences, numSequences);
    printSequences(sequences, numSequences);

    return 0;
}