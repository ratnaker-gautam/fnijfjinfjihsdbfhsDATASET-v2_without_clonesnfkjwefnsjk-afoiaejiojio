//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: protected
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <assert.h>

#define NUM_THREADS     4

struct thread_data {
    int tid;
    int sum;
};

pthread_t threads[NUM_THREADS];
pthread_mutex_t mutex;
pthread_attr_t attr;

void *child_thread(void *arg) {
    struct thread_data *data = (struct thread_data *)arg;
    int i;

    printf("Child thread %d started.\n", data->tid);

    pthread_mutex_lock(&mutex);

    for (i = 0; i < 100000; i++) {
        data->sum += i;
    }

    pthread_mutex_unlock(&mutex);

    printf("Child thread %d finished.\n", data->tid);

    return NULL;
}

int main(int argc, char *argv[]) {
    int i, j, status;
    struct thread_data data[NUM_THREADS];

    pthread_mutex_init(&mutex, NULL);
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].tid = i;
        data[i].sum = 0;
        pthread_create(&threads[i], &attr, child_thread, (void *)&data[i]);
    }

    for (j = 0; j < NUM_THREADS; j++) {
        pthread_join(threads[j], NULL);
    }

    int sum = 0;
    for (i = 0; i < NUM_THREADS; i++) {
        sum += data[i].sum;
    }

    printf("Total sum: %d\n", sum);

    pthread_attr_destroy(&attr);
    pthread_mutex_destroy(&mutex);

    return 0;
}