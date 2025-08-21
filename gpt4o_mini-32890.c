//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Define the number of threads
#define NUM_THREADS 5

// Function to be executed by each thread
void *express_gratitude(void *thread_id) {
    long tid = (long)thread_id;

    // Simulating gratitude actions
    switch (tid) {
        case 0:
            printf("Thread %ld: Thanks for the fresh air we breathe!\n", tid);
            break;
        case 1:
            printf("Thread %ld: Grateful for the friends and family who support us!\n", tid);
            break;
        case 2:
            printf("Thread %ld: Thank you to the researchers who innovate and inspire!\n", tid);
            break;
        case 3:
            printf("Thread %ld: Appreciation for our pets who bring us joy!\n", tid);
            break;
        case 4:
            printf("Thread %ld: A big thank you to the food that nourishes us!\n", tid);
            break;
        default:
            printf("Thread %ld: Every day is a chance to be thankful!\n", tid);
            break;
    }

    // Simulate some work being done
    sleep(1);
    printf("Thread %ld: Finished expressing gratitude.\n", tid);
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    long t;

    // Create the threads
    for (t = 0; t < NUM_THREADS; t++) {
        printf("Main: Creating thread %ld\n", t);
        rc = pthread_create(&threads[t], NULL, express_gratitude, (void *)t);
        
        // Error handling for thread creation
        if (rc) {
            printf("Error: Unable to create thread %ld, return code: %d\n", t, rc);
            exit(-1);
        }
    }

    // Join the threads back to the main thread
    for (t = 0; t < NUM_THREADS; t++) {
        rc = pthread_join(threads[t], NULL);
        if (rc) {
            printf("Error: Unable to join thread %ld, return code: %d\n", t, rc);
            exit(-1);
        }
        printf("Main: Thread %ld has completed.\n", t);
    }

    printf("Main: All threads completed their gratitude tasks. Exiting the program.\n");
    pthread_exit(NULL);
}