//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_KEYS 100

typedef struct {
    char key[MAX_KEYS];
    int value;
} Data;

typedef struct {
    Data data;
    int id;
} ThreadData;

void *search(void *arg) {
    ThreadData *threadData = (ThreadData *) arg;
    char key = threadData->data.key[threadData->id];
    Data data = threadData->data;
    int i;

    for (i = 0; i < data.value; i++) {
        if (data.key[i] == key) {
            printf("Thread %d found key '%c' at position %d\n", threadData->id, key, i);
            pthread_exit(0);
        }
    }

    printf("Thread %d did not find key '%c'\n", threadData->id, key);
    pthread_exit(0);
}

int main() {
    int i;
    char keys[MAX_KEYS] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    Data data = { keys, strlen(keys) };
    pthread_t threads[MAX_THREADS];

    for (i = 0; i < MAX_THREADS; i++) {
        ThreadData threadData = { data, i };
        pthread_create(&threads[i], NULL, search, &threadData);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}