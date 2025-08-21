//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_CHROMOSOME_COUNT 50
#define MAX_GENOME_SIZE 5000000

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
} Sequence;

typedef struct {
    Sequence chromosome[MAX_CHROMOSOME_COUNT];
    int chromosome_count;
    int genome_size;
} Genome;

void generate_random_sequence(Sequence *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence->sequence[i] = 'A' + rand() % 4;
    }
    sequence->length = length;
}

void generate_genome(Genome *genome) {
    for (int i = 0; i < genome->chromosome_count; i++) {
        generate_random_sequence(&genome->chromosome[i], rand() % MAX_SEQUENCE_LENGTH + 1);
    }
    genome->genome_size = 0;
    for (int i = 0; i < genome->chromosome_count; i++) {
        genome->genome_size += genome->chromosome[i].length;
    }
}

void print_sequence(Sequence sequence) {
    printf("Sequence: %s\n", sequence.sequence);
    printf("Length: %d\n", sequence.length);
}

void print_genome(Genome genome) {
    printf("Genome:\n");
    for (int i = 0; i < genome.chromosome_count; i++) {
        print_sequence(genome.chromosome[i]);
    }
    printf("Genome Size: %d\n", genome.genome_size);
}

int main() {
    srand(time(NULL));
    Genome genome;
    generate_genome(&genome);
    print_genome(genome);
    return 0;
}