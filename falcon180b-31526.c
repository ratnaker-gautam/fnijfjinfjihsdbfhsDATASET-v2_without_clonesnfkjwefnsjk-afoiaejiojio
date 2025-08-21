//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_READ_LENGTH 100
#define NUM_READS 1000

int main() {
    srand(time(NULL));

    // Generate random genome sequence
    char genome_sequence[MAX_SEQUENCE_LENGTH];
    for (int i = 0; i < MAX_SEQUENCE_LENGTH; i++) {
        genome_sequence[i] = rand() % 4 + 'A';
    }

    // Generate random reads
    char reads[NUM_READS][MAX_READ_LENGTH];
    for (int i = 0; i < NUM_READS; i++) {
        int read_length = rand() % MAX_READ_LENGTH + 1;
        for (int j = 0; j < read_length; j++) {
            reads[i][j] = rand() % 4 + 'A';
        }
        reads[i][read_length] = '\0';
    }

    // Align reads to genome sequence
    int num_aligned_reads = 0;
    for (int i = 0; i < NUM_READS; i++) {
        int read_pos = 0;
        int genome_pos = 0;
        while (read_pos < strlen(reads[i]) && genome_pos < strlen(genome_sequence)) {
            if (reads[i][read_pos] == genome_sequence[genome_pos]) {
                read_pos++;
                genome_pos++;
            } else {
                read_pos += 1;
            }
        }
        if (read_pos == strlen(reads[i])) {
            num_aligned_reads++;
        }
    }

    // Print alignment results
    printf("Number of aligned reads: %d\n", num_aligned_reads);

    return 0;
}