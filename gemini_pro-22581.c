//GEMINI-pro DATASET v1.0 Category: Genome Sequencing Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_READ_LENGTH 100
#define MAX_NUM_READS 1000

int main() {
    // Set the random seed
    srand(time(NULL));

    // Create an array of possible nucleotides
    char nucleotides[] = {'A', 'C', 'G', 'T'};

    // Generate a random sequence of nucleotides
    char sequence[MAX_READ_LENGTH];
    for (int i = 0; i < MAX_READ_LENGTH; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }

    // Generate a random number of reads
    int num_reads = rand() % MAX_NUM_READS;

    // Create an array of reads
    char reads[MAX_NUM_READS][MAX_READ_LENGTH];
    for (int i = 0; i < num_reads; i++) {
        // Generate a random start position for the read
        int start = rand() % (MAX_READ_LENGTH - MAX_READ_LENGTH);

        // Copy the nucleotides from the sequence to the read
        for (int j = 0; j < MAX_READ_LENGTH; j++) {
            reads[i][j] = sequence[start + j];
        }

        // Add some random errors to the read
        for (int j = 0; j < MAX_READ_LENGTH; j++) {
            if (rand() % 100 < 1) {
                reads[i][j] = nucleotides[rand() % 4];
            }
        }
    }

    // Print the reads to a file
    FILE *fp = fopen("reads.txt", "w");
    for (int i = 0; i < num_reads; i++) {
        fprintf(fp, "%s\n", reads[i]);
    }
    fclose(fp);

    return 0;
}