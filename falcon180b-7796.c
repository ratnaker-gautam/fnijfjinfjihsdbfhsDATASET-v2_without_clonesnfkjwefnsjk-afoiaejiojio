//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 1000000
#define MAX_GENOME_LENGTH 1000000000
#define NUM_THREADS 4

typedef struct {
    char *sequence;
    int length;
} Sequence;

typedef struct {
    Sequence *sequences;
    int num_sequences;
} Genome;

void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = 'A' + rand() % 4;
    }
    sequence[length] = '\0';
}

void *thread_func(void *arg) {
    Genome *genome = (Genome *)arg;
    int start_index = 0;
    int end_index = genome->num_sequences / NUM_THREADS;
    if (end_index * NUM_THREADS < genome->num_sequences) {
        end_index++;
    }
    for (int i = start_index; i < end_index; i++) {
        Sequence *sequence = genome->sequences + i;
        fprintf(stdout, ">Sequence %d\n%s\n", i + 1, sequence->sequence);
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    int genome_length = MAX_GENOME_LENGTH;
    Genome genome;
    genome.num_sequences = genome_length / MAX_SEQUENCE_LENGTH;
    genome.sequences = malloc(genome.num_sequences * sizeof(Sequence));

    for (int i = 0; i < genome.num_sequences; i++) {
        Sequence *sequence = genome.sequences + i;
        sequence->sequence = malloc(MAX_SEQUENCE_LENGTH * sizeof(char));
        generate_random_sequence(sequence->sequence, MAX_SEQUENCE_LENGTH);
        sequence->length = MAX_SEQUENCE_LENGTH;
    }

    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &genome);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    free(genome.sequences);
    return 0;
}