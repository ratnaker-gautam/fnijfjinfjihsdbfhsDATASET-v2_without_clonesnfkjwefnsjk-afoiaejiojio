//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 1000000
#define MAX_MUTATIONS 100
#define MAX_THREADS 4

typedef struct {
    char *sequence;
    int length;
    int num_mutations;
} Sequence;

void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = 'A' + rand() % 4;
    }
    sequence[length] = '\0';
}

void mutate_sequence(char *sequence, int num_mutations) {
    for (int i = 0; i < num_mutations; i++) {
        int index = rand() % strlen(sequence);
        char old_base = sequence[index];
        char new_base = 'A' + rand() % 4;
        sequence[index] = new_base;
    }
}

void *thread_func(void *arg) {
    Sequence *seq = (Sequence *) arg;
    char *result = malloc(seq->length + 1);
    strcpy(result, seq->sequence);
    mutate_sequence(result, seq->num_mutations);
    printf("Thread %d generated sequence: %s\n", seq->num_mutations, result);
    free(result);
    return NULL;
}

int main() {
    srand(time(NULL));
    int num_sequences = 10;
    int num_threads = 4;
    Sequence *sequences = malloc(num_sequences * sizeof(Sequence));
    for (int i = 0; i < num_sequences; i++) {
        sequences[i].sequence = malloc(MAX_SEQUENCE_LENGTH + 1);
        generate_random_sequence(sequences[i].sequence, MAX_SEQUENCE_LENGTH);
        sequences[i].length = strlen(sequences[i].sequence);
        sequences[i].num_mutations = rand() % MAX_MUTATIONS + 1;
    }
    pthread_t threads[num_threads];
    for (int i = 0; i < num_threads; i++) {
        int index = rand() % num_sequences;
        pthread_create(&threads[i], NULL, thread_func, &sequences[index]);
    }
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    free(sequences);
    return 0;
}