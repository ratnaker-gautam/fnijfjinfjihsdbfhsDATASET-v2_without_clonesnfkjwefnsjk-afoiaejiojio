//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DNA_LENGTH 1000000

typedef struct {
    char *dna;
    int length;
} DNA;

void *dna_sequencing(void *arg) {
    DNA *dna = (DNA *) arg;
    char *sequence = "ACGT";
    int i;

    for (i = 0; i < dna->length; i++) {
        dna->dna[i] = sequence[rand() % 4];
    }

    printf("Sequenced DNA: %s\n", dna->dna);

    return NULL;
}

int main() {
    int num_threads, i;
    pthread_t threads[10];
    DNA dna[10];

    // Initialize DNA structures
    for (i = 0; i < 10; i++) {
        dna[i].dna = (char *) malloc(MAX_DNA_LENGTH);
        dna[i].length = rand() % MAX_DNA_LENGTH + 1;
    }

    // Create threads for sequencing
    num_threads = 10;
    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, dna_sequencing, &dna[i]);
    }

    // Join threads
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}