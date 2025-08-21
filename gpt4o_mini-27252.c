//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define READ_LENGTH 100
#define NUM_READS 10

typedef struct {
    char *sequence;
    int position;
} Read;

char *generate_random_sequence(int length) {
    const char *bases = "ACGT";
    char *sequence = (char *)malloc(length + 1);
    for (int i = 0; i < length; i++) {
        sequence[i] = bases[rand() % 4];
    }
    sequence[length] = '\0';
    return sequence;
}

void create_genome(char *genome, int length) {
    for (int i = 0; i < length; i++) {
        genome[i] = "ACGT"[rand() % 4];
    }
    genome[length] = '\0';
}

Read generate_read(char *genome, int genome_length) {
    Read read;
    read.position = rand() % (genome_length - READ_LENGTH);
    read.sequence = (char *)malloc((READ_LENGTH + 1) * sizeof(char));
    strncpy(read.sequence, &genome[read.position], READ_LENGTH);
    read.sequence[READ_LENGTH] = '\0';
    return read;
}

void print_genome_and_reads(char *genome, Read reads[], int num_reads) {
    printf("Generated Genome: %s\n", genome);
    for (int i = 0; i < num_reads; i++) {
        printf("Read %d (position %d): %s\n", i + 1, reads[i].position, reads[i].sequence);
    }
}

void free_reads(Read reads[], int num_reads) {
    for (int i = 0; i < num_reads; i++) {
        free(reads[i].sequence);
    }
}

int main() {
    srand((unsigned int)time(NULL));

    char genome[MAX_GENOME_LENGTH + 1];
    create_genome(genome, MAX_GENOME_LENGTH);

    Read reads[NUM_READS];
    for (int i = 0; i < NUM_READS; i++) {
        reads[i] = generate_read(genome, MAX_GENOME_LENGTH);
    }

    print_genome_and_reads(genome, reads, NUM_READS);
    free_reads(reads, NUM_READS);

    return 0;
}