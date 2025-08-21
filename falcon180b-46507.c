//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 1000000 // Maximum length of sequence
#define MAX_READ_LENGTH 100 // Maximum length of read
#define NUM_READS 1000 // Number of reads to generate
#define SEED 42 // Seed value for random number generator

// Function prototypes
void generate_sequence(char *sequence, int length);
void generate_reads(char *sequence, int length, char **reads, int num_reads);
void print_reads(char **reads, int num_reads);

int main() {
    char sequence[MAX_SEQUENCE_LENGTH];
    char *reads[NUM_READS];
    int i, j, length;

    srand(SEED); // Set seed value for random number generator

    length = rand() % MAX_SEQUENCE_LENGTH + 1; // Generate random sequence length
    generate_sequence(sequence, length); // Fill sequence with random nucleotides

    generate_reads(sequence, length, reads, NUM_READS); // Generate reads from sequence

    printf("Sequence:\n%s\n", sequence);
    printf("Reads:\n");
    for (i = 0; i < NUM_READS; i++) {
        printf("Read %d: %s\n", i+1, reads[i]);
    }

    return 0;
}

void generate_sequence(char *sequence, int length) {
    int i;

    for (i = 0; i < length; i++) {
        sequence[i] = rand() % 4 + 'A'; // A, C, G or T
    }

    sequence[length] = '\0'; // Terminate string
}

void generate_reads(char *sequence, int length, char **reads, int num_reads) {
    int i, j, read_length;

    for (i = 0; i < num_reads; i++) {
        reads[i] = (char *) malloc(MAX_READ_LENGTH * sizeof(char));

        read_length = rand() % MAX_READ_LENGTH + 1; // Generate random read length

        for (j = 0; j < read_length; j++) {
            reads[i][j] = sequence[rand() % length]; // Copy nucleotides from sequence
        }

        reads[i][read_length] = '\0'; // Terminate string
    }
}

void print_reads(char **reads, int num_reads) {
    int i;

    for (i = 0; i < num_reads; i++) {
        printf("Read %d: %s\n", i+1, reads[i]);
    }
}