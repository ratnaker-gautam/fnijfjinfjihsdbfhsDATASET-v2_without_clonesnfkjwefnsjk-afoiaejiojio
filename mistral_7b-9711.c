//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define LENGTH_OF_SEQUENCE 10000
#define NUM_OF_BASES 4
#define NUM_OF_READS 10
#define READ_LENGTH 50

typedef struct {
    char base[READ_LENGTH + 1];
    int start;
    int end;
} Read;

typedef struct {
    char sequence[LENGTH_OF_SEQUENCE + 1];
    int length;
} Genome;

void generate_random_sequence(Genome* genome) {
    for (int i = 0; i < LENGTH_OF_SEQUENCE; i++) {
        genome->sequence[i] = (char)(rand() % NUM_OF_BASES + 'A');
    }
    genome->length = LENGTH_OF_SEQUENCE;
}

void read_sequence_from_file(FILE* file, Genome* genome) {
    fgets(genome->sequence, LENGTH_OF_SEQUENCE + 1, file);
    genome->sequence[strlen(genome->sequence) - 1] = '\0';
    genome->length = strlen(genome->sequence);
}

void simulate_sequencing(Genome genome, Read reads[NUM_OF_READS]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_OF_READS; i++) {
        Read* read = &reads[i];
        int start_index = rand() % (genome.length - READ_LENGTH);
        int end_index = start_index + READ_LENGTH;

        strncpy(read->base, genome.sequence + start_index, READ_LENGTH);
        read->base[READ_LENGTH] = '\0';

        read->start = start_index;
        read->end = end_index;
    }
}

int main() {
    Genome genome;
    FILE* file = fopen("sequence.txt", "r");

    if (file != NULL) {
        read_sequence_from_file(file, &genome);
        fclose(file);
    } else {
        printf("Error: Could not open file sequence.txt\n");
        return 1;
    }

    if (genome.length > LENGTH_OF_SEQUENCE) {
        printf("Error: Genome sequence too long\n");
        return 1;
    }

    generate_random_sequence(&genome);

    Read reads[NUM_OF_READS];
    simulate_sequencing(genome, reads);

    printf("\nOriginal Genome Sequence:\n");
    puts(genome.sequence);

    printf("\nSequencing Reads:\n");
    for (int i = 0; i < NUM_OF_READS; i++) {
        printf("Read %d:\n", i + 1);
        printf("Base sequence: %s\n", reads[i].base);
        printf("Start position: %d\n", reads[i].start);
        printf("End position: %d\n", reads[i].end);
        printf("\n");
    }

    return 0;
}