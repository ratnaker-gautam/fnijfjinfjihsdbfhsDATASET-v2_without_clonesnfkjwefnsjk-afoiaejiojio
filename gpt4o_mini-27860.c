//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <signal.h>

#define BUFFER_SIZE 5
#define NUM_ITEMS 10

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;

pthread_mutex_t mutex;
pthread_cond_t empty;
pthread_cond_t full;

void* producer(void* param) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        pthread_mutex_lock(&mutex);

        while ((in + 1) % BUFFER_SIZE == out) { // Buffer is full
            pthread_cond_wait(&empty, &mutex);
        }

        buffer[in] = i; // Produce an item
        printf("Produced: %d\n", buffer[in]);
        in = (in + 1) % BUFFER_SIZE;

        pthread_cond_signal(&full); // Signal that the buffer is not empty
        pthread_mutex_unlock(&mutex);
        sleep(rand() % 2); // Simulate variable production time
    }
    pthread_exit(0);
}

void* consumer(void* param) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        pthread_mutex_lock(&mutex);

        while (in == out) { // Buffer is empty
            pthread_cond_wait(&full, &mutex);
        }

        int item = buffer[out]; // Consume an item
        printf("Consumed: %d\n", item);
        out = (out + 1) % BUFFER_SIZE;

        pthread_cond_signal(&empty); // Signal that the buffer is not full
        pthread_mutex_unlock(&mutex);
        sleep(rand() % 2); // Simulate variable consumption time
    }
    pthread_exit(0);
}

int main() {
    pthread_t prod_thread, cons_thread;

    // Initialize mutex and condition variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&empty, NULL);
    pthread_cond_init(&full, NULL);

    // Create producer and consumer threads
    srand(time(NULL)); // Seed for random number generation
    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    // Wait for both threads to finish
    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    // Clean up
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&empty);
    pthread_cond_destroy(&full);

    return 0;
}