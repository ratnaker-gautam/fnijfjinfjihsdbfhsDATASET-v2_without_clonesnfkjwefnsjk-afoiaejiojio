//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DNA_SEQ_LENGTH 1000000
#define NUM_THREADS 4

typedef struct {
    char *dna_seq;
    int seq_len;
} DNA_SEQ;

DNA_SEQ *generate_random_dna_seq(int seq_len) {
    DNA_SEQ *dna_seq = malloc(sizeof(DNA_SEQ));
    dna_seq->dna_seq = malloc(seq_len + 1);
    dna_seq->seq_len = seq_len;

    for (int i = 0; i < seq_len; i++) {
        dna_seq->dna_seq[i] = 'A' + rand() % 4;
    }
    dna_seq->dna_seq[seq_len] = '\0';

    return dna_seq;
}

void *thread_func(void *arg) {
    DNA_SEQ *dna_seq = arg;
    int start_pos = 0;
    int end_pos = dna_seq->seq_len / NUM_THREADS;

    for (int i = start_pos; i < end_pos; i++) {
        // Do some analysis on the DNA sequence here
        printf("Thread %d analyzing position %d\n", pthread_self(), i);
        fflush(stdout);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    DNA_SEQ *dna_seq = generate_random_dna_seq(MAX_DNA_SEQ_LENGTH);

    pthread_t threads[NUM_THREADS];
    int rc;

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, dna_seq);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    free(dna_seq->dna_seq);
    free(dna_seq);

    return 0;
}