//GEMINI-pro DATASET v1.0 Category: Genome Sequencing Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define READ_LENGTH 100
#define COVERAGE 10
#define NUM_BASES 4
#define PROBABILITIES {0.25, 0.25, 0.25, 0.25}

double probabilities[NUM_BASES] = PROBABILITIES;

char generate_base() {
    double r = (double)rand() / RAND_MAX;

    for (int i = 0; i < NUM_BASES; i++) {
        if (r < probabilities[i]) {
            return "ACGT"[i];
        }
        r -= probabilities[i];
    }

    return 'N';  // Should never reach here
}

void generate_read(char *read) {
    for (int i = 0; i < READ_LENGTH; i++) {
        read[i] = generate_base();
    }
    read[READ_LENGTH] = '\0';
}

void simulate_sequencing(int num_reads) {
    char reads[num_reads][READ_LENGTH + 1];

    for (int i = 0; i < num_reads; i++) {
        generate_read(reads[i]);
    }

    // Output the reads
    for (int i = 0; i < num_reads; i++) {
        printf("%s\n", reads[i]);
    }
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    int num_reads = COVERAGE * READ_LENGTH;  // Calculate the number of reads needed for the desired coverage

    simulate_sequencing(num_reads);

    return 0;
}