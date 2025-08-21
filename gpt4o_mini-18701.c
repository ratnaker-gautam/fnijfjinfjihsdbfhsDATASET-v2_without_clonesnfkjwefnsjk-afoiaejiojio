//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <semaphore.h>

#define NUM_THREADS 5
#define DATA_POINTS 10

typedef struct {
    int thread_id;
    int* data;
    sem_t* semaphore;
} thread_data;

void *process_data(void *threadarg) {
    thread_data *my_data;
    my_data = (thread_data *) threadarg;
    int id = my_data->thread_id;
    int* data = my_data->data;
    sem_t* semaphore = my_data->semaphore;

    for (int i = 0; i < DATA_POINTS; i++) {
        sem_wait(semaphore);
        data[i] += id * 10; // Adding thread ID as a modifier
        printf("Thread %d processed data[%d] = %d\n", id, i, data[i]);
        sem_post(semaphore);
        usleep(100000); // Sleep for 100 milliseconds for simulation
    }
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data thread_data_array[NUM_THREADS];
    int rc;
    int data[DATA_POINTS];
    sem_t semaphore;

    // Initialize data and semaphore
    for (int i = 0; i < DATA_POINTS; i++) {
        data[i] = i; // Sample data
    }

    sem_init(&semaphore, 0, 1); // Binary semaphore

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data_array[i].thread_id = i;
        thread_data_array[i].data = data;
        thread_data_array[i].semaphore = &semaphore;

        rc = pthread_create(&threads[i], NULL, process_data, (void *)&thread_data_array[i]);
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy semaphore
    sem_destroy(&semaphore);

    // Display the final data
    printf("Final processed data:\n");
    for (int i = 0; i < DATA_POINTS; i++) {
        printf("data[%d] = %d\n", i, data[i]);
    }

    return 0;
}