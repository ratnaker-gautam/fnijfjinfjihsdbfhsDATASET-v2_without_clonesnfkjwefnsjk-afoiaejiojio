//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET_SIZE 4
#define MAX_SEQUENCE_LENGTH 1000
#define GENome_SIZE (MAX_SEQUENCE_LENGTH * 2)

typedef struct {
    char base;
    int count;
} nucleotide_t;

void create_genome(char *genome, int length) {
    for (int i = 0; i < length; i++) {
        genome[i] = (rand() % ALPHABET_SIZE) + 'A';
    }
}

void count_nucleotides(char *genome, nucleotide_t *nucleotides) {
    for (int i = 0; i < MAX_SEQUENCE_LENGTH; i++) {
        switch (genome[i]) {
            case 'A':
                nucleotides[0].count++;
                break;
            case 'C':
                nucleotides[1].count++;
                break;
            case 'G':
                nucleotides[2].count++;
                break;
            case 'T':
                nucleotides[3].count++;
                break;
            default:
                fprintf(stderr, "Invalid base: %c\n", genome[i]);
                exit(1);
        }
    }
}

void print_nucleotides(nucleotide_t *nucleotides) {
    printf("Nucleotide counts:\n");
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        printf("%c: %d\n", nucleotides[i].base, nucleotides[i].count);
    }
}

int main() {
    char genome[GENome_SIZE];
    nucleotide_t nucleotides[ALPHABET_SIZE];

    srand(time(NULL));

    create_genome(genome, MAX_SEQUENCE_LENGTH);

    printf("Generated genome:\n%s\n", genome);

    count_nucleotides(genome, nucleotides);

    print_nucleotides(nucleotides);

    free(genome);

    return 0;
}