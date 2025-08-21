//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_OPERATORS 100
#define MAX_THREADS 10

typedef struct {
    char *input;
    char *output;
    int thread_id;
} thread_data;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *calculate(void *data) {
    thread_data *tdata = (thread_data *) data;

    char *input = tdata->input;
    char *output = tdata->output;
    int thread_id = tdata->thread_id;

    pthread_mutex_lock(&mutex);
    printf("Thread %d started. Input: %s\n", thread_id, input);
    fflush(stdout);
    pthread_mutex_unlock(&mutex);

    int result = atoi(input);
    sprintf(output, "Thread %d result: %d", thread_id, result);

    pthread_mutex_lock(&mutex);
    printf("Thread %d finished. Output: %s\n", thread_id, output);
    fflush(stdout);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].input = malloc(10);
        data[i].output = malloc(50);
        sprintf(data[i].input, "%d", i);
        sprintf(data[i].output, "Thread %d output", i);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, calculate, &data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}