//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_BUF_SIZE 100

// Semaphore for synchronization
sem_t mutex;

// Shared memory segment
char shared_mem[MAX_BUF_SIZE];

// Initialize semaphore
void init_semaphore() {
    sem_init(&mutex, 0, 1);
}

// Wait for semaphore
void wait_semaphore() {
    sem_wait(&mutex);
}

// Signal semaphore
void signal_semaphore() {
    sem_post(&mutex);
}

// Function to be executed by child process
void *child_func(void *arg) {
    char *message = (char *) arg;
    strcpy(shared_mem, message);
}

// Main function
int main() {
    pthread_t thread_id;
    char message[MAX_BUF_SIZE] = "Hello, world!";

    // Initialize semaphore
    init_semaphore();

    // Create child thread
    pthread_create(&thread_id, NULL, child_func, (void *) message);

    // Wait for child thread to finish
    pthread_join(thread_id, NULL);

    // Print message from shared memory
    printf("Message from shared memory: %s\n", shared_mem);

    return 0;
}