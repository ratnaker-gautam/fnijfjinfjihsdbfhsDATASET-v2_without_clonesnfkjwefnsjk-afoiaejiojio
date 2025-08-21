//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 10
#define BUFFER_SIZE 20

//Shared buffer between threads
char buffer[BUFFER_SIZE];

//Semaphore to control access to the buffer
sem_t buffer_sem;

//Function to initialize the semaphore
void init_semaphore() {
    sem_init(&buffer_sem, 0, 1);
}

//Function to wait for the semaphore
void wait_semaphore() {
    sem_wait(&buffer_sem);
}

//Function to signal the semaphore
void signal_semaphore() {
    sem_post(&buffer_sem);
}

//Function to be executed by each thread
void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    char msg[10];
    sprintf(msg, "Thread %d", thread_id);

    //Wait for the semaphore
    wait_semaphore();

    //Write to the shared buffer
    strcpy(buffer, msg);

    //Signal the semaphore
    signal_semaphore();

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    //Initialize the semaphore
    init_semaphore();

    //Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    //Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    //Print the final buffer
    printf("Final buffer: %s\n", buffer);

    return 0;
}