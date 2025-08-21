//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_SEQUENCES 5
#define SEQUENCE_LENGTH 10
#define MAX_DELAY 3

// Structure to hold sequence data
typedef struct {
    char sequence[SEQUENCE_LENGTH + 1];
    int id;
} GenomeSequence;

// Function to generate a random sequence of DNA
void generate_random_sequence(GenomeSequence *genomeSeq) {
    const char *nucleotides = "ACGT";
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        genomeSeq->sequence[i] = nucleotides[rand() % 4];
    }
    genomeSeq->sequence[SEQUENCE_LENGTH] = '\0'; // Null-terminate the string
}

// Function to simulate sequencing with a delay
void *simulate_sequencing(void *arg) {
    GenomeSequence *genomeSeq = (GenomeSequence *)arg;
    printf("Starting sequencing for ID: %d\n", genomeSeq->id);
    
    // Simulate random delay
    int delay = rand() % MAX_DELAY + 1;
    sleep(delay);
    
    printf("Completed sequencing for ID: %d with sequence: %s\n", genomeSeq->id, genomeSeq->sequence);
    return NULL;
}

// Main function to manage asynchronous sequencing
int main() {
    pthread_t threads[NUM_SEQUENCES];
    GenomeSequence genomeSequences[NUM_SEQUENCES];

    // Seed the random number generator
    srand(time(NULL));

    // Generate sequences and create threads for sequencing
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        genomeSequences[i].id = i + 1;
        generate_random_sequence(&genomeSequences[i]);

        if (pthread_create(&threads[i], NULL, simulate_sequencing, (void *)&genomeSequences[i]) != 0) {
            fprintf(stderr, "Error creating thread for ID: %d\n", genomeSequences[i].id);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining thread for ID: %d\n", genomeSequences[i].id);
            return 1;
        }
    }

    printf("All sequencing completed!\n");
    return 0;
}