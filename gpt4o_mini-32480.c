//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define NUM_ITERATIONS 10

pthread_mutex_t lock;
int shared_counter = 0;

void* thread_function(void* threadid) {
    long tid = (long)threadid;
    int local_counter = 0;

    for (int i = 0; i < NUM_ITERATIONS; i++) {
        pthread_mutex_lock(&lock);

        // Update the shared resource
        shared_counter++;
        local_counter++;

        printf("Thread #%ld incremented shared_counter to %d\n", tid, shared_counter);
        
        pthread_mutex_unlock(&lock);

        // Simulate some work being done
        sleep(rand() % 3);
    }

    printf("Thread #%ld has finished its work with a local_counter of %d\n", tid, local_counter);
    pthread_exit(NULL);
}

int main(int argc, char* argv[]) {
    srand(time(NULL));
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&lock, NULL);
    
    printf("Starting %d threads...\n", NUM_THREADS);

    for (long i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, thread_function, (void*)i) != 0) {
            fprintf(stderr, "Error creating thread #%ld\n", i);
            return 1;
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final value of shared_counter: %d\n", shared_counter);

    pthread_mutex_destroy(&lock);
    printf("Goodbye from the multithreaded land!\n");

    return 0;
}