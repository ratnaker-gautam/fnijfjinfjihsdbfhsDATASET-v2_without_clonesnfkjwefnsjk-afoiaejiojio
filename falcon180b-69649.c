//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000000
#define MAX_READ_LENGTH 10000
#define NUM_READS 1000
#define NUM_MUTATIONS 1000

int main() {
    srand(time(NULL));

    // Generate random genome sequence
    char genome_sequence[MAX_SEQUENCE_LENGTH];
    int sequence_length = rand() % MAX_SEQUENCE_LENGTH + 1;
    for (int i = 0; i < sequence_length; i++) {
        genome_sequence[i] = rand() % 4;
    }
    genome_sequence[sequence_length] = '\0';

    // Generate random reads
    char reads[NUM_READS][MAX_READ_LENGTH];
    int read_lengths[NUM_READS];
    for (int i = 0; i < NUM_READS; i++) {
        read_lengths[i] = rand() % MAX_READ_LENGTH + 1;
        for (int j = 0; j < read_lengths[i]; j++) {
            reads[i][j] = rand() % 4;
        }
        reads[i][read_lengths[i]] = '\0';
    }

    // Introduce mutations
    for (int i = 0; i < NUM_MUTATIONS; i++) {
        int read_index = rand() % NUM_READS;
        int position = rand() % read_lengths[read_index];
        reads[read_index][position] = rand() % 4;
    }

    // Align reads to genome
    int genome_pos = 0;
    for (int i = 0; i < NUM_READS; i++) {
        int read_pos = 0;
        while (read_pos < read_lengths[i]) {
            if (genome_sequence[genome_pos] == reads[i][read_pos]) {
                genome_pos++;
                read_pos++;
            } else {
                genome_pos++;
            }
        }
        printf("Alignment of read %d: ", i);
        for (int j = 0; j < read_lengths[i]; j++) {
            if (reads[i][j] == genome_sequence[genome_pos - read_lengths[i] + j]) {
                printf("*");
            } else {
                printf("-");
            }
        }
        printf("\n");
    }

    return 0;
}