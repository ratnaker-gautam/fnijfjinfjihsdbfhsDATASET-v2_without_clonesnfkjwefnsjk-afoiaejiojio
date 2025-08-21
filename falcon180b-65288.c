//Falcon-180B DATASET v1.0 Category: Memory management ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_REQUESTS 100

typedef struct {
    int id;
    char name[20];
} thread_data_t;

typedef struct {
    int count;
    sem_t mutex;
} shared_data_t;

shared_data_t shared;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;

    for (i = 0; i < 5; i++) {
        sem_wait(&shared.mutex);
        printf("Thread %d (%s) is requesting memory...\n", data->id, data->name);
        shared.count++;
        printf("Thread %d (%s) has been allocated %d bytes of memory.\n", data->id, data->name, shared.count);
        sem_post(&shared.mutex);
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int i;

    sem_init(&shared.mutex, 0, 1);

    for (i = 0; i < MAX_THREADS; i++) {
        sprintf(data[i].name, "Thread %d", i + 1);
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}