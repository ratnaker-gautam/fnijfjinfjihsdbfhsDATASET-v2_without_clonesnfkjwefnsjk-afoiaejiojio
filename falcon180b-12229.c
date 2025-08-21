//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum length of the genome sequence
#define MAX_SEQUENCE_LENGTH 10000

// Define the possible nucleotides
#define A 0
#define C 1
#define G 2
#define T 3

// Define the possible mutations
#define DEL 0
#define INS 1
#define SUB 2
#define NONE 3

// Define the mutation probabilities
#define DEL_PROB 0.01
#define INS_PROB 0.01
#define SUB_PROB 0.1

int main() {
    srand(time(NULL));

    // Initialize the genome sequence
    char sequence[MAX_SEQUENCE_LENGTH];
    int length = 0;
    for (int i = 0; i < MAX_SEQUENCE_LENGTH; i++) {
        sequence[i] = (char) ('A' + rand() % 4);
        length++;
    }

    // Simulate mutations
    for (int i = 0; i < length; i++) {
        int mutation = rand() % 4;
        if (mutation == DEL) {
            length--;
        } else if (mutation == INS) {
            length++;
        }
    }

    // Print the final genome sequence
    printf("Genome sequence:\n");
    for (int i = 0; i < length; i++) {
        printf("%c", sequence[i]);
    }
    printf("\n");

    return 0;
}