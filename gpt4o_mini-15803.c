//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MAX_COUNT 10

typedef struct {
    int thread_id;
    int count_to;
} thread_data;

// Function to simulate processing in a thread
void *simulate_work(void *arg) {
    thread_data *data = (thread_data *)arg;

    printf("Thread %d is starting.\n", data->thread_id);
    
    for(int i = 1; i <= data->count_to; i++) {
        printf("Thread %d: count %d\n", data->thread_id, i);
        sleep(1);  // Simulating some workload
    }
    
    printf("Thread %d has finished.\n", data->thread_id);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data thread_data_array[NUM_THREADS];
    int rc;

    for(int i = 0; i < NUM_THREADS; i++) {
        thread_data_array[i].thread_id = i + 1;
        thread_data_array[i].count_to = MAX_COUNT;
        
        printf("Creating thread %d\n", i + 1);
        rc = pthread_create(&threads[i], NULL, simulate_work, (void *)&thread_data_array[i]);
        
        if (rc) {
            fprintf(stderr, "Error:unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Wait for all threads to complete
    for(int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have completed their work.\n");
    pthread_exit(NULL);
}