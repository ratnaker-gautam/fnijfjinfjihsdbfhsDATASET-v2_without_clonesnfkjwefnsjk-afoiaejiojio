//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_READS 1000000
#define MAX_THREADS 4

typedef struct {
    int start;
    int end;
} Read;

Read reads[MAX_READS];
int num_reads;

void *run(void *arg) {
    int thread_id = *(int *) arg;
    int start = thread_id * (num_reads / MAX_THREADS) + 1;
    int end = start + (num_reads / MAX_THREADS) - 1;

    for (int i = start; i <= end; i++) {
        printf("Thread %d is processing read %d\n", thread_id, i);
        fflush(stdout);
        usleep(1000000); // simulate processing time
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    num_reads = rand() % MAX_READS + 1;

    for (int i = 0; i < num_reads; i++) {
        reads[i].start = rand() % 1000000;
        reads[i].end = rand() % 1000000;
    }

    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, run, &thread_ids[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}