//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_RECORDS 1000
#define MAX_KEY_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    int id;
    char name[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Record;

typedef struct {
    int start;
    int end;
} ThreadData;

Record database[MAX_RECORDS];
pthread_t threads[MAX_THREADS];
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *threadFunction(void *data) {
    ThreadData *threadData = data;
    int i;

    for (i = threadData->start; i <= threadData->end; i++) {
        pthread_mutex_lock(&lock);
        if (database[i].name[0]!= '\0') {
            printf("Thread %d: %s = %s\n", pthread_self(), database[i].name, database[i].value);
        }
        pthread_mutex_unlock(&lock);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threadId;

    for (i = 0; i < MAX_RECORDS; i++) {
        database[i].id = i;
        database[i].name[0] = '\0';
        database[i].value[0] = '\0';
    }

    for (i = 0; i < MAX_THREADS; i++) {
        ThreadData threadData;

        threadData.start = i * (MAX_RECORDS / MAX_THREADS);
        threadData.end = (i == MAX_THREADS - 1)? MAX_RECORDS - 1 : (i + 1) * (MAX_RECORDS / MAX_THREADS) - 1;
        pthread_create(&threads[i], NULL, threadFunction, &threadData);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}