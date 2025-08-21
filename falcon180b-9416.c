//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 4

struct thread_data {
    int id;
    int start;
    int end;
};

void *sum_thread(void *data) {
    struct thread_data *tdata = (struct thread_data *)data;
    int sum = 0;
    int i;

    for (i = tdata->start; i <= tdata->end; i++) {
        sum += i;
    }

    printf("Thread %d: Sum is %d\n", tdata->id, sum);

    pthread_exit(0);
}

int main(int argc, char *argv[]) {
    pthread_t threads[NUM_THREADS];
    int i;
    int start = 1;
    int end = 1000000;
    int chunk = end / NUM_THREADS;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        struct thread_data *tdata = (struct thread_data *)malloc(sizeof(struct thread_data));
        tdata->id = i + 1;
        tdata->start = start;
        tdata->end = (i == NUM_THREADS - 1)? end : start + chunk - 1;

        pthread_create(&threads[i], NULL, sum_thread, tdata);
        start += chunk;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}