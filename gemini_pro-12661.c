//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: realistic
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>

// Mutex to protect shared data
pthread_mutex_t mutex;

// Condition variable to wait for data to be produced
pthread_cond_t data_ready;

// Shared data buffer
int buffer;

// Flag to indicate if data is ready to be consumed
int data_available = 0;

// Producer thread
void *producer(void *arg)
{
    while (1)
    {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for the consumer to consume the data
        while (data_available == 0)
        {
            pthread_cond_wait(&data_ready, &mutex);
        }

        // Reset the data_available flag
        data_available = 0;

        // Produce data
        buffer = rand() % 100;

        // Signal to the consumer that data is ready
        pthread_cond_signal(&data_ready);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Sleep for a random amount of time
        sleep(rand() % 5);
    }

    return NULL;
}

// Consumer thread
void *consumer(void *arg)
{
    while (1)
    {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for the producer to produce data
        while (data_available == 0)
        {
            pthread_cond_wait(&data_ready, &mutex);
        }

        // Consume data
        printf("Consumed: %d\n", buffer);

        // Signal to the producer that data has been consumed
        data_available = 1;

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Sleep for a random amount of time
        sleep(rand() % 5);
    }

    return NULL;
}

int main()
{
    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&data_ready, NULL);

    // Create the producer and consumer threads
    pthread_t producer_thread;
    pthread_t consumer_thread;
    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    // Wait for the threads to finish
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&data_ready);

    return 0;
}