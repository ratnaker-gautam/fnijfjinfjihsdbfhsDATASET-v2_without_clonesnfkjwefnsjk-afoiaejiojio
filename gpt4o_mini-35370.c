//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_THREADS 5

typedef struct {
    int thread_id;
    char *message;
} thread_data;

void *thread_function(void *arg) {
    thread_data *data = (thread_data *)arg;
    printf("Thread %d: %s\n", data->thread_id, data->message);
    sleep(1); // Simulate work
    printf("Thread %d has completed work.\n", data->thread_id);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data thread_data_array[NUM_THREADS];
    
    const char *messages[NUM_THREADS] = {
        "Hello from thread 0",
        "Hello from thread 1",
        "Hello from thread 2",
        "Hello from thread 3",
        "Hello from thread 4"
    };

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data_array[i].thread_id = i;
        thread_data_array[i].message = strdup(messages[i]);
        
        int rc = pthread_create(&threads[i], NULL, thread_function, (void *)&thread_data_array[i]);
        if (rc) {
            printf("Error: Unable to create thread %d, %d\n", i, rc);
            exit(-1);
        }
    }
    
    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        free(thread_data_array[i].message);
    }
    
    printf("All threads completed successfully.\n");
    return 0;
}