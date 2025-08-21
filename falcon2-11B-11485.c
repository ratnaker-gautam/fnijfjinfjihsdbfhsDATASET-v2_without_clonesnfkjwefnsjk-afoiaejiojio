//Falcon2-11B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BASES 4

int main() {
    char genome[NUM_BASES];

    // Initialize genome with random bases
    for (int i = 0; i < NUM_BASES; i++) {
        genome[i] = 'A' + rand() % 3;
    }

    // Print genome
    printf("Genome:\n");
    for (int i = 0; i < NUM_BASES; i++) {
        printf("%c", genome[i]);
    }
    printf("\n");

    // Simulate sequencing
    char read1[NUM_BASES];
    char read2[NUM_BASES];
    char error_rate = 0.01;

    for (int i = 0; i < NUM_BASES; i++) {
        read1[i] = genome[i];
        read2[i] = genome[i];
    }

    for (int i = 0; i < NUM_BASES; i++) {
        if (rand() < error_rate) {
            // Flip a random base in the read
            int random_base = rand() % NUM_BASES;
            read1[i] = 'A' + (random_base % 3);
            read2[i] = 'A' + (random_base % 3);
        }
    }

    // Print reads
    printf("Read 1:\n");
    for (int i = 0; i < NUM_BASES; i++) {
        printf("%c", read1[i]);
    }
    printf("\n");
    printf("Read 2:\n");
    for (int i = 0; i < NUM_BASES; i++) {
        printf("%c", read2[i]);
    }
    printf("\n");

    return 0;
}