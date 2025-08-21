//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_SEQUENCES 5
#define SEQUENCE_LENGTH 20

typedef struct {
    int id;
    char sequence[SEQUENCE_LENGTH + 1];
} DnaSequence;

DnaSequence sequences[MAX_SEQUENCES];
pthread_mutex_t mutex_lock;

void *sequence_simulation(void *arg) {
    DnaSequence *seq = (DnaSequence *)arg;
    
    // Simulate DNA sequencing by generating a random sequence
    char nucleobases[] = "ACGT";
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        seq->sequence[i] = nucleobases[rand() % 4];
    }
    seq->sequence[SEQUENCE_LENGTH] = '\0';

    // Lock to safely print the sequence
    pthread_mutex_lock(&mutex_lock);
    printf("Sequencing DNA ID %d: %s\n", seq->id, seq->sequence);
    pthread_mutex_unlock(&mutex_lock);

    return NULL;
}

void generate_sequences() {
    for (int i = 0; i < MAX_SEQUENCES; i++) {
        sequences[i].id = i + 1;
        pthread_t thread;
        pthread_create(&thread, NULL, sequence_simulation, (void *)&sequences[i]);
        pthread_detach(thread);
        
        // Introduce a small delay before starting the next thread
        usleep(100000); // 100ms delay
    }
}

int main() {
    srand(time(NULL));
    pthread_mutex_init(&mutex_lock, NULL);

    printf("Starting Genome Sequencing Simulation...\n");
    generate_sequences();

    // Give enough time for all threads to complete
    sleep(3);

    pthread_mutex_destroy(&mutex_lock);
    printf("Genome Sequencing Simulation Complete!\n");

    return 0;
}