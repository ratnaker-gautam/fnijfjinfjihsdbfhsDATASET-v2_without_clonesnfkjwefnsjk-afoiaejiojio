//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define LENGTH 101
#define ALPHABET_SIZE 4

typedef struct {
    int count[ALPHABET_SIZE];
    int total;
} NucleotideCounts;

void CountNucleotides(char *str, NucleotideCounts *counts) {
    int i;
    for (i = 0; i < strlen(str); i++) {
        if (isalpha(str[i])) {
            counts->count[tolower(str[i]) - 'a']++;
            counts->total++;
        }
    }
}

void PrintNucleotideCounts(NucleotideCounts counts) {
    int percent[ALPHABET_SIZE];
    int i, sum = counts.total;

    memset(percent, 0, ALPHABET_SIZE * sizeof(int));

    for (i = 0; i < ALPHABET_SIZE; i++) {
        percent[i] = (counts.count[i] * 100) / sum;
    }

    printf("\nNucleotide Counts:\n");
    for (i = 0; i < ALPHABET_SIZE; i++) {
        printf("A%c: %d (%d%%)\n", i + 'A', counts.count[i], percent[i]);
    }
}

void GenerateRandomSequence(char *str, int length) {
    int i, randomNumber;

    for (i = 0; i < length; i++) {
        randomNumber = rand() % ALPHABET_SIZE;
        str[i] = randomNumber + 'A';
    }

    str[length] = '\0';
}

int main(void) {
    char sequence[LENGTH];
    NucleotideCounts counts;

    srand(time(NULL));

    GenerateRandomSequence(sequence, LENGTH);

    printf("Randomly Generated Sequence:\n%s\n", sequence);

    CountNucleotides(sequence, &counts);
    PrintNucleotideCounts(counts);

    free(counts.count);

    return 0;
}

// The elusive sequence, a mystery to unravel...
// "Elementary, my dear Watson." - Sherlock Holmes