//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000000
#define MAX_ALPHABET_SIZE 26

// Function prototypes
void generateRandomSequence(char *sequence, int length);
void printSequence(char *sequence);
void countNucleotides(char *sequence);

int main() {
    srand(time(NULL));
    char sequence[MAX_SEQUENCE_LENGTH];
    int length = rand() % MAX_SEQUENCE_LENGTH + 1;

    printf("Generating random DNA sequence of length %d...\n", length);
    generateRandomSequence(sequence, length);
    printf("Random DNA sequence:\n");
    printSequence(sequence);
    countNucleotides(sequence);

    return 0;
}

void generateRandomSequence(char *sequence, int length) {
    const char alphabet[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = alphabet[rand() % 4];
    }
    sequence[length] = '\0';
}

void printSequence(char *sequence) {
    int i = 0;
    while (sequence[i]!= '\0') {
        printf("%c", sequence[i]);
        i++;
    }
    printf("\n");
}

void countNucleotides(char *sequence) {
    int aCount = 0, cCount = 0, gCount = 0, tCount = 0;
    for (int i = 0; sequence[i]!= '\0'; i++) {
        switch (sequence[i]) {
            case 'A':
            case 'a':
                aCount++;
                break;
            case 'C':
            case 'c':
                cCount++;
                break;
            case 'G':
            case 'g':
                gCount++;
                break;
            case 'T':
            case 't':
                tCount++;
                break;
            default:
                break;
        }
    }
    printf("A: %d\nC: %d\nG: %d\nT: %d\n", aCount, cCount, gCount, tCount);
}