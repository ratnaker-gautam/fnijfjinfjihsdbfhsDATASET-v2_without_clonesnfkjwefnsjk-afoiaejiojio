//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_THREADS 4

int data[MAX_NUM];
pthread_mutex_t mutex;

void init(void) {
    int i;
    for (i = 0; i < MAX_NUM; i++) {
        data[i] = i;
    }
}

void *runner(void *arg) {
    int thread_id = *(int *) arg;
    int start = thread_id * MAX_NUM / MAX_THREADS;
    int end = (thread_id + 1) * MAX_NUM / MAX_THREADS;
    int sum = 0;

    for (int i = start; i < end; i++) {
        pthread_mutex_lock(&mutex);
        sum += data[i];
        pthread_mutex_unlock(&mutex);
    }

    printf("Thread %d sum: %d\n", thread_id, sum);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];
    int i;

    srand(time(NULL));
    init();

    for (i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, runner, &thread_ids[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}