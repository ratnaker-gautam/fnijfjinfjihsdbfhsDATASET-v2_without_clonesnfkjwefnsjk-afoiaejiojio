//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEQ_LENGTH 50
#define NUM_READS 3

typedef struct {
    char nucleotide;
    int quality;
} Nucleotide;

void generate_random_sequence(Nucleotide* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i].nucleotide = (i % 4) + 'A';
        sequence[i].quality = rand() % 100 + 1;
    }
}

void print_sequence(Nucleotide* sequence, int length) {
    for (int i = 0; i < length; i++) {
        printf("%c%d ", sequence[i].nucleotide, sequence[i].quality);
    }
    printf("\n");
}

int count_nucleotide(Nucleotide* sequence, int length, char nucleotide) {
    int count = 0;
    for (int i = 0; i < length; i++) {
        if (sequence[i].nucleotide == nucleotide) {
            count++;
        }
    }
    return count;
}

int main() {
    Nucleotide sequences[NUM_READS][SEQ_LENGTH];

    srand(time(NULL));

    for (int read = 0; read < NUM_READS; read++) {
        generate_random_sequence(sequences[read], SEQ_LENGTH);
    }

    printf("Read 1:\n");
    print_sequence(sequences[0], SEQ_LENGTH);

    printf("Read 2:\n");
    print_sequence(sequences[1], SEQ_LENGTH);

    printf("Read 3:\n");
    print_sequence(sequences[2], SEQ_LENGTH);

    printf("\nNucleotide counts:\n");

    char nucleotides[] = {'A', 'C', 'G', 'T'};

    for (int i = 0; i < 4; i++) {
        int count = 0;
        for (int read = 0; read < NUM_READS; read++) {
            count += count_nucleotide(sequences[read], SEQ_LENGTH, nucleotides[i]);
        }
        printf("%c: %d\n", nucleotides[i], count);
    }

    return 0;
}