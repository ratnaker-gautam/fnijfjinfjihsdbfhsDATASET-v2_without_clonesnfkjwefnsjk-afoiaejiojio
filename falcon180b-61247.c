//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_SHARED_MEMORY 1024

typedef struct {
    int id;
    char name[20];
    int shared_memory_index;
} thread_data_t;

sem_t mutex;
sem_t full;
sem_t empty;
char shared_memory[MAX_SHARED_MEMORY];

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, MAX_THREADS);
}

void cleanup_semaphores() {
    sem_destroy(&mutex);
    sem_destroy(&full);
    sem_destroy(&empty);
}

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int shared_memory_index = data->shared_memory_index;

    sem_wait(&empty);
    sem_wait(&mutex);

    sprintf(shared_memory + shared_memory_index * 50, "Thread %d: %s", data->id, data->name);

    sem_post(&mutex);
    sem_post(&full);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int i;

    init_semaphores();

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        sprintf(data[i].name, "Thread %d", i + 1);
        data[i].shared_memory_index = i * 50;

        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    cleanup_semaphores();

    return 0;
}