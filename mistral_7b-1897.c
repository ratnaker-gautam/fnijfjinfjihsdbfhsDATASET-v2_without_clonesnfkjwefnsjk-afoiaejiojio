//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BASES 4
#define LENGTH 1000
#define READ_LENGTH 50
#define NUM_READS 20
#define SEED 1337

void generate_random_read(char *read, int read_length) {
    int base;
    int i;
    srand(SEED + time(NULL));

    for (i = 0; i < read_length; ++i) {
        base = rand() % BASES;
        read[i] = base + 'A';
    }
    read[read_length] = '\0';
}

int compare_reads(const void *read1, const void *read2) {
    return strcmp((char *)read1, (char *)read2);
}

int main() {
    int i, j;
    int k;
    char genome[LENGTH + 1];
    char reads[NUM_READS][READ_LENGTH + 1];
    int reads_count[NUM_READS];

    // Initialize genome with random bases
    for (i = 0; i < LENGTH; ++i) {
        genome[i] = rand() % BASES + 'A';
    }
    genome[LENGTH] = '\0';

    // Generate random reads and count their occurrences
    for (i = 0; i < NUM_READS; ++i) {
        generate_random_read(reads[i], READ_LENGTH);
        qsort(reads, NUM_READS, sizeof(reads[0]), compare_reads);

        for (j = 0, k = 0; j < NUM_READS && reads[j][0] != genome[k]; ++j) {}

        if (j < NUM_READS) {
            reads_count[i] = j + 1;
        } else {
            int index = -1;
            for (j = 0; j < i; ++j) {
                if (strcmp(reads[i], reads[j]) == 0) {
                    index = j;
                    break;
                }
            }
            if (index != -1) {
                reads_count[i] = reads_count[index];
            } else {
                reads_count[i] = 1;
            }
        }

        printf("Read %d: %s\n", i + 1, reads[i]);
        printf("Occurrences: %d\n", reads_count[i]);
        printf("\n");
    }

    return 0;
}