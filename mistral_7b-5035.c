//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GENome_LENGTH 100000
#define ALPHABET_SIZE 4
#define SEQUENCE_COUNT 10

typedef struct {
    char base;
    int count;
} base_count;

void generate_random_sequence(char *seq, int length) {
    int i;
    for (i = 0; i < length; i++)
        seq[i] = rand() % ALPHABET_SIZE + 'A';
}

void print_sequence(char *seq, int length) {
    int i;
    for (i = 0; i < length; i++)
        printf("%c", seq[i]);
    printf("\n");
}

void calculate_base_counts(char *seq, int length, base_count *counts) {
    int i;
    for (i = 0; i < length; i++) {
        if (seq[i] == 'A')
            counts[0].count++;
        else if (seq[i] == 'C')
            counts[1].count++;
        else if (seq[i] == 'G')
            counts[2].count++;
        else if (seq[i] == 'T')
            counts[3].count++;
    }
}

int main() {
    srand(time(NULL));
    char genome[GENome_LENGTH];
    base_count counts[ALPHABET_SIZE];
    int i, j, k;

    for (i = 0; i < SEQUENCE_COUNT; i++) {
        generate_random_sequence(genome, GENome_LENGTH);
        calculate_base_counts(genome, GENome_LENGTH, counts);
        printf("Sequence %d:\n", i + 1);
        print_sequence(genome, GENome_LENGTH);
        printf("Base counts:\n");
        for (j = 0; j < ALPHABET_SIZE; j++) {
            printf("%c : %d\n", counts[j].base + 'A', counts[j].count);
            for (k = 0; k < counts[j].count; k++) {
                genome[GENome_LENGTH * rand() / RAND_MAX % SEQUENCE_COUNT] = counts[j].base;
            }
        }
    }

    return 0;
}