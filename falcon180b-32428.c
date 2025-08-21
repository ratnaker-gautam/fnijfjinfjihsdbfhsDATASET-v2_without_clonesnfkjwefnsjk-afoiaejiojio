//Falcon-180B DATASET v1.0 Category: Memory management ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_MEMORY_ALLOCATIONS 1000
#define MEMORY_ALLOCATION_SIZE 100

// Global variables
int memory[MAX_MEMORY_ALLOCATIONS];
int memory_size[MAX_MEMORY_ALLOCATIONS];
int memory_count = 0;
int thread_count = 0;
pthread_mutex_t memory_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t memory_cond = PTHREAD_COND_INITIALIZER;

void* thread_allocate_memory(void* arg) {
    int thread_id = *(int*) arg;
    int count = 0;
    while (true) {
        pthread_mutex_lock(&memory_mutex);
        if (memory_count == MAX_MEMORY_ALLOCATIONS) {
            printf("Thread %d is waiting for memory allocation\n", thread_id);
            pthread_cond_wait(&memory_cond, &memory_mutex);
        }
        for (int i = 0; i < MAX_MEMORY_ALLOCATIONS; i++) {
            if (memory_size[i] == 0) {
                memory_size[i] = MEMORY_ALLOCATION_SIZE;
                memory[i] = i * MEMORY_ALLOCATION_SIZE;
                memory_count++;
                printf("Thread %d has allocated memory at index %d\n", thread_id, i);
                pthread_cond_signal(&memory_cond);
                count++;
                break;
            }
        }
        pthread_mutex_unlock(&memory_mutex);
        if (count == 10) {
            break;
        }
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_allocate_memory, &thread_ids[i]);
    }
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}