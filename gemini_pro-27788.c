//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Shared buffer between threads
char buffer[BUFFER_SIZE];

// Mutex to protect the buffer
pthread_mutex_t mutex;

// Condition variable to signal when the buffer is full
pthread_cond_t cond_full;

// Condition variable to signal when the buffer is empty
pthread_cond_t cond_empty;

// Thread function for the producer thread
void *producer(void *arg) {
    while (1) {
        // Acquire the lock on the buffer
        pthread_mutex_lock(&mutex);

        // Wait until the buffer is empty
        while (buffer[0] != '\0') {
            pthread_cond_wait(&cond_empty, &mutex);
        }

        // Generate a random string
        int len = rand() % BUFFER_SIZE;
        for (int i = 0; i < len; i++) {
            buffer[i] = 'a' + rand() % 26;
        }
        buffer[len] = '\0';

        // Signal that the buffer is full
        pthread_cond_signal(&cond_full);

        // Release the lock on the buffer
        pthread_mutex_unlock(&mutex);

        // Sleep for a random amount of time
        sleep(rand() % 5);
    }

    return NULL;
}

// Thread function for the consumer thread
void *consumer(void *arg) {
    while (1) {
        // Acquire the lock on the buffer
        pthread_mutex_lock(&mutex);

        // Wait until the buffer is full
        while (buffer[0] == '\0') {
            pthread_cond_wait(&cond_full, &mutex);
        }

        // Consume the data from the buffer
        printf("Consumed: %s\n", buffer);

        // Reset the buffer
        buffer[0] = '\0';

        // Signal that the buffer is empty
        pthread_cond_signal(&cond_empty);

        // Release the lock on the buffer
        pthread_mutex_unlock(&mutex);

        // Sleep for a random amount of time
        sleep(rand() % 5);
    }

    return NULL;
}

int main() {
    // Initialize the mutex and condition variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond_full, NULL);
    pthread_cond_init(&cond_empty, NULL);

    // Create the producer and consumer threads
    pthread_t producer_thread, consumer_thread;
    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    // Join the threads
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    // Destroy the mutex and condition variables
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond_full);
    pthread_cond_destroy(&cond_empty);

    return 0;
}