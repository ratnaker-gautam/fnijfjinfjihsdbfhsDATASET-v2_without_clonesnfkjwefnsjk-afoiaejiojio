//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 100000 // Number of nucleotides in a genome
#define ALPHABET_SIZE 4 // A, C, G, T

typedef struct {
    char base;
    int count;
} nucleotide_t;

void generate_random_genome(char genome[]) {
    int i;
    for (i = 0; i < N; i++) {
        genome[i] = (char) (rand() % ALPHABET_SIZE + 'A');
    }
}

void count_nucleotides(char genome[], nucleotide_t nucleotides[]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < ALPHABET_SIZE; j++) {
            if (genome[i] == (char) (j + 'A')) {
                nucleotides[j].count++;
                break;
            }
        }
    }
}

void print_nucleotides(nucleotide_t nucleotides[]) {
    int i;
    for (i = 0; i < ALPHABET_SIZE; i++) {
        printf("%c: %d\n", i + 'A', nucleotides[i].count);
    }
}

int main() {
    char genome[N];
    srand(time(NULL));

    printf("Randomly generated genome:\n");
    generate_random_genome(genome);
    puts(genome);

    printf("\nNucleotide frequencies:\n");
    nucleotide_t nucleotides[ALPHABET_SIZE];
    count_nucleotides(genome, nucleotides);
    print_nucleotides(nucleotides);

    return 0;
}