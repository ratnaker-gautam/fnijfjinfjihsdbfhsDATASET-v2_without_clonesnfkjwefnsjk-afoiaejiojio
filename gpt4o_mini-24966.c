//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_THREADS 10
#define MAX_DEPTH 5

typedef struct {
    int depth;
    int thread_id;
} thread_data_t;

void* recursive_function(void* arg) {
    thread_data_t* data = (thread_data_t*)arg;

    // Base case: stop recursion if max depth is reached
    if (data->depth > MAX_DEPTH) {
        free(data);
        return NULL;
    }
    
    printf("Thread %d at depth %d\n", data->thread_id, data->depth);
    sleep(1);  // Simulate some work being done

    pthread_t new_thread;
    int rc;

    // Prepare data for child thread
    thread_data_t* new_data = malloc(sizeof(thread_data_t));
    if (new_data == NULL) {
        fprintf(stderr, "Failed to allocate memory for new thread data\n");
        free(data);
        return NULL;
    }
    
    new_data->depth = data->depth + 1;
    new_data->thread_id = data->thread_id + 1;

    // Create new thread
    rc = pthread_create(&new_thread, NULL, recursive_function, (void*)new_data);
    
    if (rc) {
        fprintf(stderr, "Error creating thread: %d\n", rc);
        free(new_data);
        free(data);
        return NULL;
    }

    // Join the thread to ensure it finishes before proceeding
    pthread_join(new_thread, NULL);
    
    free(data);
    return NULL;
}

int main() {
    pthread_t main_thread;
    thread_data_t* main_data = malloc(sizeof(thread_data_t));

    if (main_data == NULL) {
        fprintf(stderr, "Failed to allocate memory for main thread data\n");
        return EXIT_FAILURE;
    }

    main_data->depth = 1;
    main_data->thread_id = 1;

    // Create the first thread
    int rc = pthread_create(&main_thread, NULL, recursive_function, (void*)main_data);
    if (rc) {
        fprintf(stderr, "Error creating main thread: %d\n", rc);
        free(main_data);
        return EXIT_FAILURE;
    }

    // Join the main thread to ensure all work is done
    pthread_join(main_thread, NULL);
    printf("All threads have completed.\n");

    return EXIT_SUCCESS;
}