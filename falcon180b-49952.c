//Falcon-180B DATASET v1.0 Category: Memory management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define NUM_ALLOCS 1000

typedef struct {
    int thread_id;
    char *buffer;
    size_t size;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;
    for (i = 0; i < NUM_ALLOCS; i++) {
        data->buffer = (char *) malloc(data->size);
        if (data->buffer == NULL) {
            printf("Thread %d failed to allocate memory\n", data->thread_id);
            exit(1);
        }
        memset(data->buffer, 'a' + data->thread_id, data->size);
        free(data->buffer);
        data->buffer = NULL;
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i;
        data[i].size = 1024 + i * 64;
        data[i].buffer = NULL;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}