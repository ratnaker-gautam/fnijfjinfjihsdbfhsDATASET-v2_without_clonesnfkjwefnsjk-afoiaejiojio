//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: synchronous
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

/* Create a semaphore to synchronize access to the shared buffer. */
sem_t buffer_semaphore;

/* Create a buffer to store the data. */
int buffer[10];

/* Create a thread function to produce data. */
void *producer(void *arg)
{
    int i;

    /* Produce data and put it into the buffer. */
    for (i = 0; i < 10; i++)
    {
        /* Wait for the semaphore to be signaled. */
        sem_wait(&buffer_semaphore);

        /* Put the data into the buffer. */
        buffer[i] = i;

        /* Signal the semaphore to indicate that the buffer is full. */
        sem_post(&buffer_semaphore);
    }

    return NULL;
}

/* Create a thread function to consume data. */
void *consumer(void *arg)
{
    int i;

    /* Consume data from the buffer. */
    for (i = 0; i < 10; i++)
    {
        /* Wait for the semaphore to be signaled. */
        sem_wait(&buffer_semaphore);

        /* Get the data from the buffer. */
        printf("%d\n", buffer[i]);

        /* Signal the semaphore to indicate that the buffer is empty. */
        sem_post(&buffer_semaphore);
    }

    return NULL;
}

/* Create the producer and consumer threads. */
int main()
{
    pthread_t producer_thread;
    pthread_t consumer_thread;

    /* Initialize the semaphore. */
    sem_init(&buffer_semaphore, 0, 1);

    /* Create the producer thread. */
    pthread_create(&producer_thread, NULL, producer, NULL);

    /* Create the consumer thread. */
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    /* Wait for the producer and consumer threads to finish. */
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    /* Destroy the semaphore. */
    sem_destroy(&buffer_semaphore);

    return 0;
}