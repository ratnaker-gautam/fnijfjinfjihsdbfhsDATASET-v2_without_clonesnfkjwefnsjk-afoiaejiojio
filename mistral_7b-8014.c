//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: minimalist
#define N 100000
#define ALPHABET_SIZE 4
#define READ_LENGTH 50

typedef struct {
    int start;
    int end;
} Sequence;

typedef struct {
    Sequence seq[N];
    int count;
} Genome;

void generate_random_sequences(Genome *genome) {
    int i;
    for (i = 0; i < N; i++) {
        genome->seq[i].start = rand() % (N - READ_LENGTH + 1) + READ_LENGTH;
        genome->seq[i].end = genome->seq[i].start + READ_LENGTH;
    }
    genome->count = N;
}

int sequence_overlap(Sequence a, Sequence b) {
    int length_overlap = 0;
    int start_a = a.start;
    int start_b = b.start;
    int end_a = a.end;
    int end_b = b.end;

    if (end_a < start_b) return 0;
    if (end_b < start_a) return 0;

    if (start_a > end_b) {
        Sequence temp = a;
        a = b;
        b = temp;
    }

    length_overlap = MIN(end_a, end_b) - MAX(start_a, start_b) + 1;
    return length_overlap;
}

int main() {
    int i, j;
    Genome genome;
    generate_random_sequences(&genome);

    for (i = 0; i < genome.count - 1; i++) {
        for (j = i + 1; j < genome.count; j++) {
            if (sequence_overlap(genome.seq[i], genome.seq[j]) > 0) {
                printf("Sequence %d and Sequence %d have an overlap of length %d\n", i, j, sequence_overlap(genome.seq[i], genome.seq[j]));
            }
        }
    }

    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int MIN(int a, int b) {
    return (a < b) ? a : b;
}

int MAX(int a, int b) {
    return (a > b) ? a : b;
}