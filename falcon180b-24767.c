//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#define NUM_THREADS 4
#define MAX_SEQ_LEN 1000000

typedef struct {
    char *seq;
    int len;
    int start;
    int end;
} SeqData;

SeqData *sequences;
pthread_t threads[NUM_THREADS];
pthread_mutex_t mutex;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int i, j;

    for (i = thread_id * MAX_SEQ_LEN / NUM_THREADS;
         i < (thread_id + 1) * MAX_SEQ_LEN / NUM_THREADS;
         i++) {
        for (j = 0; j < 4; j++) {
            if (sequences[i].seq[j] == 'A') {
                sequences[i].seq[j] = 'T';
            } else if (sequences[i].seq[j] == 'C') {
                sequences[i].seq[j] = 'G';
            } else if (sequences[i].seq[j] == 'G') {
                sequences[i].seq[j] = 'C';
            } else if (sequences[i].seq[j] == 'T') {
                sequences[i].seq[j] = 'A';
            }
        }
    }

    return NULL;
}

int main() {
    int i, j;
    char *seq = "AGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCTAGCT";
    int seq_len = strlen(seq);

    sequences = (SeqData *) malloc(NUM_THREADS * sizeof(SeqData));

    for (i = 0; i < NUM_THREADS; i++) {
        sequences[i].seq = (char *) malloc((MAX_SEQ_LEN / NUM_THREADS) * sizeof(char));
        strncpy(sequences[i].seq, seq, (MAX_SEQ_LEN / NUM_THREADS));
        sequences[i].len = (MAX_SEQ_LEN / NUM_THREADS);
        sequences[i].start = i * (MAX_SEQ_LEN / NUM_THREADS);
        sequences[i].end = (i + 1) * (MAX_SEQ_LEN / NUM_THREADS) - 1;
    }

    pthread_mutex_init(&mutex, NULL);

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        free(sequences[i].seq);
    }

    free(sequences);

    return 0;
}