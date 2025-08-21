//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MAX_COUNT 10

typedef struct {
    int thread_id;
    int count;
} thread_data;

void* print_hello(void* threadarg) {
    thread_data* data = (thread_data*) threadarg;
    int thread_id = data->thread_id;
    int count = data->count;
    
    for(int i = 0; i < count; i++) {
        printf("Hello from thread %d! Count: %d\n", thread_id, i + 1);
        sleep(rand() % 3); // Random sleep for demonstration
    }

    pthread_exit(NULL);
}

void create_threads(int num_threads) {
    pthread_t threads[num_threads];
    thread_data thread_args[num_threads];

    for(int i = 0; i < num_threads; i++) {
        thread_args[i].thread_id = i;
        thread_args[i].count = rand() % MAX_COUNT + 1; // Random count for each thread
        int rc = pthread_create(&threads[i], NULL, print_hello, (void*)&thread_args[i]);
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread %d, return code: %d\n", i, rc);
            exit(-1);
        }
    }
    
    // Join threads after they finish execution
    for(int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char *argv[]) {
    // Initialize random number generator
    srand(time(0));
    printf("Decentralized threading example\n");

    create_threads(NUM_THREADS);
    
    printf("All threads completed.\n");
    return 0;
}