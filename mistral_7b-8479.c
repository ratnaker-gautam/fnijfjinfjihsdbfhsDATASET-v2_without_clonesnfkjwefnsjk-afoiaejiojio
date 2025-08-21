//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define GENELENGTH 5000
#define NUM_READS 10
#define BASES "ACGT"
#define MIN_MATCH_LENGTH 5
#define READ_LENGTH 150

typedef struct {
    char read[READ_LENGTH];
    int start;
    int end;
} Alignment;

void RandomSequence(char *seq, int length) {
    int i;
    for (i = 0; i < length; i++) {
        seq[i] = BASES[rand() % 4];
    }
    seq[length] = '\0';
}

void GenerateReads(char genome[GENELENGTH]) {
    int i, j, k;
    Alignment *alignments = malloc(NUM_READS * sizeof(Alignment));

    for (i = 0; i < NUM_READS; i++) {
        RandomSequence(alignments[i].read, READ_LENGTH);

        for (j = 0; j < GENELENGTH - READ_LENGTH + 1; j++) {
            int match_length = 0;

            for (k = 0; k < READ_LENGTH && genome[j+k] != '\0' && alignments[i].read[k] != '\0'; k++) {
                if (toupper(genome[j+k]) == toupper(alignments[i].read[k])) {
                    match_length++;
                } else {
                    break;
                }
            }

            if (match_length >= MIN_MATCH_LENGTH) {
                alignments[i].start = j;
                alignments[i].end = j + READ_LENGTH - 1;
                break;
            }
        }
    }

    for (i = 0; i < NUM_READS; i++) {
        printf("Read %d: %s\n", i+1, alignments[i].read);
        printf("Alignment: %.*s\n", alignments[i].end - alignments[i].start + 1, &genome[alignments[i].start]);
    }

    free(alignments);
}

int main() {
    char genome[GENELENGTH];
    srand(time(NULL));

    printf("Genome:\n");
    RandomSequence(genome, GENELENGTH);
    printf("%s\n", genome);

    GenerateReads(genome);

    return 0;
}