//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define NUM_THREADS 3
#define BUFFER_SIZE 256
#define MAX_COUNT 100

// Structure to hold the data for each thread
typedef struct {
    int thread_id;
    char name[BUFFER_SIZE];
    int start_count;
} ThreadData;

// Function prototypes
void *counting_thread(void *threadarg);
void print_thread_info(ThreadData *data);
void handle_error(int err_code, const char *msg);

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int rc;
    
    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        snprintf(thread_data[i].name, sizeof(thread_data[i].name), "Thread-%d", i);
        thread_data[i].start_count = (i + 1) * 10; // Start counting at 10, 20, 30...
        
        // Create the thread
        rc = pthread_create(&threads[i], NULL, counting_thread, (void *)&thread_data[i]);
        handle_error(rc, "Error creating thread");
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        handle_error(rc, "Error joining thread");
    }

    printf("All threads completed successfully.\n");
    return 0;
}

// The function that each thread executes
void *counting_thread(void *threadarg) {
    ThreadData *data = (ThreadData *)threadarg;
    print_thread_info(data);
    
    for (int count = data->start_count; count <= MAX_COUNT; count += NUM_THREADS) {
        printf("%s: Counting %d\n", data->name, count);
        usleep(500000); // Sleep for 500 milliseconds for visibility
    }
    
    pthread_exit(NULL);
}

// Print thread information
void print_thread_info(ThreadData *data) {
    printf("Starting %s with starting count: %d\n", data->name, data->start_count);
}

// Error handling function
void handle_error(int err_code, const char *msg) {
    if (err_code) {
        fprintf(stderr, "%s: %s\n", msg, strerror(err_code));
        exit(EXIT_FAILURE);
    }
}