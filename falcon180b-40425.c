//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_KEYS 100
#define MAX_THREADS 10

typedef struct {
    int key;
    int value;
} KeyValue;

typedef struct {
    KeyValue *keys;
    int num_keys;
} ThreadData;

void *thread_func(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int i;

    for (i = 0; i < data->num_keys; i++) {
        printf("Key %d has value %d\n", data->keys[i].key, data->keys[i].value);
    }

    return NULL;
}

int main() {
    KeyValue keys[MAX_KEYS];
    ThreadData threads[MAX_THREADS];
    pthread_t threads_id[MAX_THREADS];
    int i, j, num_threads;

    srand(time(NULL));

    // Populate keys with random values
    for (i = 0; i < MAX_KEYS; i++) {
        keys[i].key = rand() % 100;
        keys[i].value = rand() % 100;
    }

    // Divide keys among threads
    num_threads = MAX_THREADS;
    for (i = 0; i < num_threads; i++) {
        threads[i].num_keys = MAX_KEYS / num_threads;
        for (j = i * threads[i].num_keys; j < (i + 1) * threads[i].num_keys && j < MAX_KEYS; j++) {
            threads[i].keys[j - i * threads[i].num_keys] = keys[j];
        }
    }

    // Create threads
    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads_id[i], NULL, thread_func, &threads[i]);
    }

    // Join threads
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads_id[i], NULL);
    }

    return 0;
}