//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000000
#define MAX_NUM_SEQUENCES 1000
#define MAX_NUM_THREADS 4

// Function prototypes
void generate_random_sequence(char* sequence, int length);
int compare_sequences(const void* a, const void* b);
void* worker_thread(void* arg);

int main(int argc, char* argv[]) {
    srand(time(NULL));

    int num_sequences = rand() % MAX_NUM_SEQUENCES + 1;
    int sequence_lengths[num_sequences];
    for (int i = 0; i < num_sequences; i++) {
        sequence_lengths[i] = rand() % MAX_SEQUENCE_LENGTH + 1;
    }

    char** sequences = malloc(sizeof(char*) * num_sequences);
    for (int i = 0; i < num_sequences; i++) {
        sequences[i] = malloc(sizeof(char) * sequence_lengths[i]);
        generate_random_sequence(sequences[i], sequence_lengths[i]);
    }

    qsort(sequences, num_sequences, sizeof(char*), compare_sequences);

    pthread_t threads[MAX_NUM_THREADS];
    int num_threads = rand() % MAX_NUM_THREADS + 1;
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, worker_thread, sequences[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < num_sequences; i++) {
        free(sequences[i]);
    }
    free(sequences);

    return 0;
}

void generate_random_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = rand() % 4 + 'A';
    }
    sequence[length] = '\0';
}

int compare_sequences(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void* worker_thread(void* arg) {
    char* sequence = arg;
    printf("Sequencing %s...\n", sequence);
    sleep(1);
    printf("Done sequencing %s.\n", sequence);
    return NULL;
}