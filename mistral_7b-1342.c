//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#define MAX_DNA_LENGTH 1000
#define NUM_READS 5

typedef struct {
    char dna[MAX_DNA_LENGTH];
    int start_position;
    int end_position;
} Read;

typedef struct {
    char sequence[MAX_DNA_LENGTH];
    int length;
    int position;
    bool is_read;
} Fragment;

Fragment fragments[NUM_READS];
Read reads[NUM_READS];

void generate_random_read(Read *read) {
    int i;
    for (i = 0; i < MAX_DNA_LENGTH; i++) {
        read->dna[i] = 'A' + rand() % 4;
    }
    read->start_position = rand() % (MAX_DNA_LENGTH - MAX_DNA_LENGTH / 2 + 1) + MAX_DNA_LENGTH / 2;
    read->end_position = read->start_position + rand() % (MAX_DNA_LENGTH / 2 + 1);
}

void read_sequencing_machine(Read *read, Fragment *fragment) {
    int i, j;
    bool sequence_match = false;

    strcpy(fragment->sequence, "");

    for (i = read->start_position; i <= read->end_position; i++) {
        fragment->sequence[fragment->length++] = read->dna[i];

        for (j = 0; j < fragment->length && !sequence_match; j++) {
            if (fragment->sequence[j] != fragment->sequence[fragment->length - 1]) {
                sequence_match = false;
                break;
            } else {
                sequence_match = true;
            }
        }

        if (sequence_match) {
            fragment->is_read = true;
            break;
        }
    }
}

int main() {
    int i;

    for (i = 0; i < NUM_READS; i++) {
        generate_random_read(&reads[i]);
        fragments[i].position = 0;

        while (!fragments[i].is_read) {
            read_sequencing_machine(&reads[i], &fragments[i]);
        }

        printf("Read %d: %s\n", i + 1, fragments[i].sequence);
    }

    return 0;
}