//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <math.h>

#define NUM_THREADS 10
#define MAX_VAL 1000000

int shared_data[MAX_VAL];
pthread_mutex_t mutex;

void init_array() {
    int i;
    srand(time(NULL));
    for (i = 0; i < MAX_VAL; i++) {
        shared_data[i] = rand() % 100;
    }
}

void *runner(void *arg) {
    int i, j, sum = 0;
    int start_index, end_index;

    start_index = *(int *) arg;
    end_index = start_index + MAX_VAL / NUM_THREADS;

    for (i = start_index; i < end_index; i++) {
        sum += shared_data[i];
    }

    pthread_mutex_lock(&mutex);
    printf("Thread %d calculated sum: %d\n", start_index, sum);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, thread_id;
    int start_index;

    init_array();

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}