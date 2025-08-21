//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_KEYS 1000

typedef struct {
    int id;
    char *key;
} KeyValue;

KeyValue keys[MAX_KEYS];
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *thread_func(void *arg) {
    int i;
    for (i = 0; i < MAX_KEYS; i++) {
        pthread_mutex_lock(&lock);
        printf("Thread %d: Key %d = %s\n", *(int *) arg, i, keys[i].key);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, ret;

    srand(time(NULL));

    // Populate keys array with random strings
    for (i = 0; i < MAX_KEYS; i++) {
        keys[i].id = i;
        keys[i].key = malloc(10 * sizeof(char));
        sprintf(keys[i].key, "Key%d", i);
    }

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        ret = pthread_create(&threads[i], NULL, thread_func, (void *) &i);
        if (ret) {
            printf("Error: Unable to create thread, %d\n", ret);
            exit(-1);
        }
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}