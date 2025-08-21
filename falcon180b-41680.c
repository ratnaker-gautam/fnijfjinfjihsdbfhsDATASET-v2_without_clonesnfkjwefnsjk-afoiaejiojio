//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>

#define MAX_NUMBERS 100
#define NUM_THREADS 5

// Semaphore to synchronize access to shared data
sem_t lock;

// Shared data
int numbers[MAX_NUMBERS];

// Function prototypes
void *thread_func(void *arg);
int main() {
    int i, rand_num, sum = 0;
    pthread_t threads[NUM_THREADS];
    int thread_id[NUM_THREADS];

    // Initialize semaphore
    sem_init(&lock, 0, 1);

    // Populate shared array with random numbers
    srand(time(NULL));
    for (i = 0; i < MAX_NUMBERS; i++) {
        rand_num = rand() % 100;
        numbers[i] = rand_num;
        sum += rand_num;
    }

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        thread_id[i] = i + 1;
        pthread_create(&threads[i], NULL, thread_func, &thread_id[i]);
    }

    // Wait for threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print sum of all numbers
    printf("Sum of all numbers: %d\n", sum);

    return 0;
}

// Thread function
void *thread_func(void *arg) {
    int thread_id = *((int *) arg);
    int i, j, my_sum = 0;

    // Lock semaphore before accessing shared data
    sem_wait(&lock);

    // Calculate sum of a subset of numbers
    for (i = thread_id * MAX_NUMBERS / NUM_THREADS; i < (thread_id + 1) * MAX_NUMBERS / NUM_THREADS && i < MAX_NUMBERS; i++) {
        my_sum += numbers[i];
    }

    // Unlock semaphore after accessing shared data
    sem_post(&lock);

    // Print sum calculated by this thread
    printf("Thread %d calculated sum: %d\n", thread_id, my_sum);

    return NULL;
}