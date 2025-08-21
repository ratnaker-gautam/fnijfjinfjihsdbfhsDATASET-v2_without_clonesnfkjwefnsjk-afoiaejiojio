//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

int *data;
int num_threads;
int thread_id;
pthread_t threads[MAX_THREADS];
pthread_mutex_t lock;

void *runner(void *arg) {
    int start = *(int *) arg;
    int end = start + MAX_SIZE / num_threads;

    for (int i = start; i < end; i++) {
        pthread_mutex_lock(&lock);
        data[i] += 1;
        pthread_mutex_unlock(&lock);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    int max_size = MAX_SIZE;
    int num_threads = rand() % MAX_THREADS + 1;
    int thread_size = max_size / num_threads;

    data = (int *) malloc(max_size * sizeof(int));
    for (int i = 0; i < max_size; i++) {
        data[i] = rand() % 100;
    }

    num_threads = num_threads;
    pthread_t threads[num_threads];

    for (int i = 0; i < num_threads; i++) {
        int start = i * thread_size;
        int end = (i == num_threads - 1)? max_size : (i + 1) * thread_size;

        pthread_create(&threads[i], NULL, runner, &start);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < max_size; i++) {
        printf("%d ", data[i]);
    }

    return 0;
}