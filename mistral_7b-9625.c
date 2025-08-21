//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_GENome_SIZE 50000
#define ALPHABET_SIZE 4
#define NUM_READS 10

typedef struct {
    char sequence[MAX_GENome_SIZE];
    int length;
} Read;

typedef struct {
    char genome[MAX_GENome_SIZE];
    int length;
} Genome;

void generate_random_read(Read *read) {
    int i;
    for (i = 0; i < read->length; i++) {
        read->sequence[i] = rand() % ALPHABET_SIZE + 'A';
    }
    read->length = rand() % MAX_GENome_SIZE + 1;
}

void read_input_genome(Genome *genome) {
    char c;
    int i = 0;
    FILE *fp = fopen("genome.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    while ((c = fgetc(fp)) != EOF) {
        genome->genome[i++] = c;
    }
    genome->length = i;
    fclose(fp);
}

void simulate_sequencing(Genome genome, Read reads[NUM_READS], int *mismatches) {
    int i, j, k, l;
    int num_mismatches = 0;
    for (i = 0; i < NUM_READS; i++) {
        generate_random_read(&reads[i]);
        for (j = 0, l = 0; j < reads[i].length && l < genome.length; j++, l++) {
            if (toupper(reads[i].sequence[j]) != toupper(genome.genome[l])) {
                num_mismatches++;
                if (j > 0 && l > 0 && toupper(reads[i].sequence[j - 1]) == toupper(genome.genome[l - 1])) {
                    printf("Mismatch at position %d in read %d and genome %d\n", j, i + 1, l + 1);
                }
            }
        }
    }
    *mismatches = num_mismatches;
}

int main() {
    Genome genome;
    Read reads[NUM_READS];
    int mismatches;
    clock_t start, end;

    read_input_genome(&genome);
    printf("Genome sequence:\n%s\n", genome.genome);
    printf("Genome length: %d\n", genome.length);

    start = clock();
    simulate_sequencing(genome, reads, &mismatches);
    end = clock();

    printf("Total mismatches: %d\n", mismatches);
    printf("Sequencing time: %.2f ms\n", (end - start) * 1000.0 / CLOCKS_PER_SEC);

    return 0;
}