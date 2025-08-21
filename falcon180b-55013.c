//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 10000 // Maximum length of a DNA sequence
#define NUM_BASES 4 // Number of possible bases (A, C, G, T)

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
} DNA;

DNA generateRandomSequence(int length) {
    DNA sequence = {0};
    sequence.length = length;

    for (int i = 0; i < length; i++) {
        sequence.sequence[i] = 'A' + rand() % NUM_BASES;
    }

    return sequence;
}

DNA readSequenceFromFile(FILE *file) {
    DNA sequence = {0};
    char buffer[MAX_SEQUENCE_LENGTH];

    fgets(buffer, MAX_SEQUENCE_LENGTH, file);
    sequence.length = strlen(buffer);
    strcpy(sequence.sequence, buffer);

    return sequence;
}

void printSequence(DNA sequence) {
    printf("Sequence: %s\n", sequence.sequence);
    printf("Length: %d\n", sequence.length);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <sequence_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    DNA sequence = readSequenceFromFile(file);
    fclose(file);

    printSequence(sequence);

    return 0;
}