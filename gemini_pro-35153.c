//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: peaceful
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

struct thread_data {
    int tid;
    int sum;
};

void *thread_function(void *arg) {
    struct thread_data *data = (struct thread_data *)arg;
    printf("Thread %d started\n", data->tid);
    
    for (int i = 0; i < 1000000; i++) {
        data->sum += i;
    }
    
    printf("Thread %d finished with sum %d\n", data->tid, data->sum);
    return NULL;
}

int main() {
    int num_threads = 4;
    pthread_t threads[num_threads];
    struct thread_data data[num_threads];

    printf("Creating %d threads...\n", num_threads);
    
    for (int i = 0; i < num_threads; i++) {
        data[i].tid = i;
        data[i].sum = 0;
        int rc = pthread_create(&threads[i], NULL, thread_function, (void *)&data[i]);
        
        if (rc != 0) {
            printf("Error creating thread %d: %s\n", i, strerror(rc));
            return EXIT_FAILURE;
        }
    }
    
    printf("Waiting for threads to finish...\n");
    
    for (int i = 0; i < num_threads; i++) {
        int rc = pthread_join(threads[i], NULL);
        
        if (rc != 0) {
            printf("Error joining thread %d: %s\n", i, strerror(rc));
            return EXIT_FAILURE;
        }
    }
    
    printf("All threads finished\n");
    
    int total_sum = 0;
    
    for (int i = 0; i < num_threads; i++) {
        total_sum += data[i].sum;
    }
    
    printf("Total sum: %d\n", total_sum);
    return EXIT_SUCCESS;
}