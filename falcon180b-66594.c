//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_THREADS 10
#define MAX_SHARED_MEMORY 1000

int shared_memory[MAX_SHARED_MEMORY];
int shared_memory_index = 0;

sem_t mutex;

void initialize_mutex() {
    sem_init(&mutex, 0, 1);
}

void destroy_mutex() {
    sem_destroy(&mutex);
}

void* thread_function(void* arg) {
    int id = *(int*)arg;
    int i;

    for (i = 0; i < 10; i++) {
        sem_wait(&mutex);
        shared_memory[shared_memory_index] = id;
        shared_memory_index++;
        printf("Thread %d added %d to shared memory\n", id, shared_memory[shared_memory_index - 1]);
        sem_post(&mutex);
        usleep(100);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    initialize_mutex();

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void*)&i);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    destroy_mutex();

    return 0;
}