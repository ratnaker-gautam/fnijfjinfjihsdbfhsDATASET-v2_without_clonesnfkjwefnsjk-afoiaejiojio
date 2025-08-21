//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <stdint.h>
#include <semaphore.h>

#define NUM_THREADS 4
#define BUFFER_SIZE 256

typedef struct {
    char* data;
    uint32_t checksum;
    int thread_id;
} ThreadData;

sem_t semaphore;

uint32_t calculate_checksum(const char* data) {
    uint32_t sum = 0;
    for (size_t i = 0; i < strlen(data); i++) {
        sum += (uint32_t)data[i];
    }
    return sum;
}

void* checksum_thread(void* arg) {
    ThreadData* thread_data = (ThreadData*)arg;
    
    // Calculate checksum
    thread_data->checksum = calculate_checksum(thread_data->data);
    
    // Wait for semaphore to print the result
    sem_wait(&semaphore);
    printf("Thread %d: Checksum of \"%s\" is %u\n", thread_data->thread_id, thread_data->data, thread_data->checksum);
    sem_post(&semaphore);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    char* inputs[NUM_THREADS] = {
        "Hello, World!",
        "Checksum Calculation",
        "Multi-threaded Programming",
        "Data Integrity Check"
    };

    // Initialize semaphore
    sem_init(&semaphore, 0, 1);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].data = inputs[i];
        thread_data[i].thread_id = i;
        pthread_create(&threads[i], NULL, checksum_thread, &thread_data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy semaphore
    sem_destroy(&semaphore);

    return 0;
}