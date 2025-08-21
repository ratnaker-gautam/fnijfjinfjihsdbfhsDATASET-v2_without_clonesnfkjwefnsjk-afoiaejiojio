//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5

typedef struct {
    int thread_id;
    char message[100];
} ThreadData;

void* display_thread_info(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    printf("Thread ID: %d, Message: %s\n", data->thread_id, data->message);
    
    // Simulated work
    sleep(1);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int rc;
    long t;

    // Initializing messages for threads
    for (t = 0; t < NUM_THREADS; t++) {
        thread_data[t].thread_id = t;
        snprintf(thread_data[t].message, sizeof(thread_data[t].message), "Hello from thread %ld!", t);
    }

    // Creating threads
    for (t = 0; t < NUM_THREADS; t++) {
        printf("Creating thread %ld...\n", t);
        rc = pthread_create(&threads[t], NULL, display_thread_info, (void*)&thread_data[t]);
        if (rc) {
            printf("Error creating thread %ld: %d\n", t, rc);
            exit(-1);
        }
    }

    // Joining threads
    for (t = 0; t < NUM_THREADS; t++) {
        rc = pthread_join(threads[t], NULL);
        if (rc) {
            printf("Error joining thread %ld: %d\n", t, rc);
            exit(-1);
        }
        printf("Thread %ld has been joined successfully!\n", t);
    }

    printf("All threads have completed their tasks peacefully.\n");
    pthread_exit(NULL);
}