//Falcon-180B DATASET v1.0 Category: Memory management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_MEMORY_SIZE 1000
#define MAX_THREADS 10

// Thread structure to hold thread id and memory address
typedef struct {
    int id;
    int *memory_address;
} thread_data_t;

// Semaphore to lock access to shared memory
sem_t memory_semaphore;

// Shared memory block
int shared_memory[MAX_MEMORY_SIZE];

// Function to initialize shared memory
void init_shared_memory() {
    int i;
    for (i = 0; i < MAX_MEMORY_SIZE; i++) {
        shared_memory[i] = 0;
    }
}

// Function to allocate memory for a thread
void* thread_function(void *arg) {
    thread_data_t *thread_data = (thread_data_t*) arg;
    int *memory_address = thread_data->memory_address;

    // Lock access to shared memory
    sem_wait(&memory_semaphore);

    // Allocate memory for the thread
    int memory_size = rand() % MAX_MEMORY_SIZE;
    *memory_address = shared_memory[memory_size];
    shared_memory[memory_size] = -1;

    // Unlock access to shared memory
    sem_post(&memory_semaphore);

    return NULL;
}

// Function to create and join threads
int main() {
    int i;

    // Initialize shared memory
    init_shared_memory();

    // Initialize semaphore
    sem_init(&memory_semaphore, 0, 1);

    // Create threads
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];
    for (i = 0; i < MAX_THREADS; i++) {
        thread_data[i].id = i;
        thread_data[i].memory_address = &shared_memory[i * MAX_MEMORY_SIZE / MAX_THREADS];
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up
    sem_destroy(&memory_semaphore);

    return 0;
}