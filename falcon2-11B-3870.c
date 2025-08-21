//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>

#define MAX_SIZE 10000
#define MAX_THREADS 10

typedef struct {
    int id;
    int key;
    int value;
} data_t;

data_t data[MAX_SIZE];

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *thread_func(void *arg) {
    int tid = *((int*)arg);
    int count = 0;

    while (1) {
        pthread_mutex_lock(&mutex);
        if (count >= MAX_SIZE) {
            pthread_mutex_unlock(&mutex);
            return NULL;
        }

        data[count].id = tid;
        data[count].key = rand() % MAX_SIZE;
        data[count].value = rand() % MAX_SIZE;

        count++;
        pthread_mutex_unlock(&mutex);

        pthread_cond_signal(&cond);
    }
}

int main() {
    srand(time(NULL));

    int num_threads = MAX_THREADS;
    pthread_t threads[num_threads];
    int thread_ids[num_threads];

    for (int i = 0; i < num_threads; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        printf("id: %d, key: %d, value: %d\n", data[i].id, data[i].key, data[i].value);
    }

    return 0;
}