//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int arr[ARRAY_SIZE];

sem_t mutex;

void *sort_thread(void *arg)
{
    int start = (int)arg;
    int end = start + ARRAY_SIZE / NUM_THREADS;

    for (int i = start; i < end; i++)
    {
        for (int j = i + 1; j < end; j++)
        {
            if (arr[i] > arr[j])
            {
                sem_wait(&mutex);
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
                sem_post(&mutex);
            }
        }
    }

    return NULL;
}

int main()
{
    srand(time(NULL));

    // Initialize the array with random numbers
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        arr[i] = rand() % 1000000;
    }

    // Initialize the semaphore
    sem_init(&mutex, 0, 1);

    // Create the sorting threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, sort_thread, (void *)(i * ARRAY_SIZE / NUM_THREADS));
    }

    // Join the sorting threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    // Destroy the semaphore
    sem_destroy(&mutex);

    // Check if the array is sorted
    for (int i = 1; i < ARRAY_SIZE; i++)
    {
        if (arr[i] < arr[i - 1])
        {
            printf("Error: Array is not sorted!\n");
            return 1;
        }
    }

    printf("Array is sorted!\n");
    return 0;
}