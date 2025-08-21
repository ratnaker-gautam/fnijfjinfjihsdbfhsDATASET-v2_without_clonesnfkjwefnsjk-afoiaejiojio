//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_KEYS 100
#define MAX_VALUES 1000

typedef struct {
    int key;
    char value[MAX_VALUES];
} entry_t;

entry_t database[MAX_KEYS];
pthread_mutex_t lock;

void *thread_func(void *arg) {
    int key = *(int *) arg;
    char value[MAX_VALUES];

    printf("Thread %d is searching for key %d...\n", pthread_self(), key);

    pthread_mutex_lock(&lock);
    for (int i = 0; i < MAX_KEYS; i++) {
        if (database[i].key == key) {
            strcpy(value, database[i].value);
            pthread_mutex_unlock(&lock);
            return value;
        }
    }
    pthread_mutex_unlock(&lock);

    printf("Thread %d could not find key %d.\n", pthread_self(), key);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int keys[MAX_THREADS];

    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < MAX_THREADS; i++) {
        keys[i] = i;
        pthread_create(&threads[i], NULL, thread_func, (void *) &keys[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}