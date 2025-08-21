//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LENGTH 100000
#define ALPHABET_SIZE 4

typedef struct {
    char base;
    int count;
} Nucleotide;

Nucleotide nucleotides[ALPHABET_SIZE];
char sequence[LENGTH];
int *positions;
int num_reads;
int read_length;

void initialize_nucleotides() {
    int i;
    for (i = 0; i < ALPHABET_SIZE; i++) {
        nucleotides[i].base = i + 'A';
        nucleotides[i].count = 0;
    }
}

void read_sequence(char *seq, int length) {
    int i;
    for (i = 0; i < length; i++) {
        sequence[i] = seq[i];
        increment_base_count(sequence[i]);
    }
}

void increment_base_count(char base) {
    nucleotides[base - 'A'].count++;
}

void calculate_positions() {
    int i, j, k, sum;
    for (i = 0; i < ALPHABET_SIZE; i++) {
        sum = 0;
        for (j = 0; j < nucleotides[i].count; j++) {
            positions[sum++] = i + j * num_reads;
        }
    }
}

void print_positions() {
    int i;
    for (i = 0; i < num_reads * read_length; i++) {
        printf("%d ", positions[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    int i;
    if (argc != 3) {
        printf("Usage: %s <num_reads> <read_length>\n", argv[0]);
        return 1;
    }

    num_reads = atoi(argv[1]);
    read_length = atoi(argv[2]);

    if (num_reads * read_length > LENGTH) {
        printf("Sequence length too short\n");
        return 1;
    }

    initialize_nucleotides();

    for (i = 0; i < num_reads; i++) {
        printf("Read %d: ", i + 1);
        scanf("%s", sequence);
        read_sequence(sequence, read_length);
    }

    positions = malloc(num_reads * read_length * sizeof(int));
    calculate_positions();
    print_positions();

    free(positions);

    return 0;
}