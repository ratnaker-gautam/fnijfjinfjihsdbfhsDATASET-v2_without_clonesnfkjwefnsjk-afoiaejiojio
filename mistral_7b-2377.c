//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define NUCLEOTIDES 4
#define SEQ_LENGTH 100
#define ALPHABET_SIZE NUCLEOTIDES
#define GENE_SIZE 1000
#define CHUNK_SIZE 100

typedef struct {
    char nucleotide;
    int count;
} Nucleotide;

void generateRandomSequence(char *sequence, int length);
void countNucleotides(char *sequence, Nucleotide nucleotides[ALPHABET_SIZE]);
void printNucleotides(Nucleotide nucleotides[ALPHABET_SIZE]);

int main(int argc, char **argv) {
    srand(time(NULL));

    char sequence[SEQ_LENGTH];
    generateRandomSequence(sequence, SEQ_LENGTH);

    Nucleotide nucleotides[ALPHABET_SIZE];
    countNucleotides(sequence, nucleotides);

    printf("\nSequencing Results:\n");
    printNucleotides(nucleotides);

    free(sequence);

    return EXIT_SUCCESS;
}

void generateRandomSequence(char *sequence, int length) {
    for (int i = 0; i < length; ++i) {
        sequence[i] = random() % NUCLEOTIDES + 'A';
    }
    sequence[length] = '\0';
}

void countNucleotides(char *sequence, Nucleotide nucleotides[ALPHABET_SIZE]) {
    for (int i = 0; i < ALPHABET_SIZE; ++i) {
        nucleotides[i].nucleotide = (char)(i + 'A');
        nucleotides[i].count = 0;
    }

    for (int i = 0; i < SEQ_LENGTH; ++i) {
        for (int j = 0; j < ALPHABET_SIZE; ++j) {
            if (nucleotides[j].nucleotide == sequence[i]) {
                nucleotides[j].count++;
                break;
            }
        }
    }
}

void printNucleotides(Nucleotide nucleotides[ALPHABET_SIZE]) {
    printf("%15s %10s\n", "Nucleotide", "Count");

    for (int i = 0; i < ALPHABET_SIZE; ++i) {
        printf("%-15c %10d\n", nucleotides[i].nucleotide, nucleotides[i].count);
    }
}