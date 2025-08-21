//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define NUM_SOURCES 5
#define DATA_POINT_SIZE 256
#define MAX_RESULT_SIZE 1024

typedef struct {
    int source_id;
    char data[DATA_POINT_SIZE];
} DataSource;

typedef struct {
    int source_id;
    char result[MAX_RESULT_SIZE];
} ProcessedData;

DataSource sources[NUM_SOURCES];
ProcessedData results[NUM_SOURCES];
pthread_mutex_t result_mutex;

void *fetch_data(void *arg) {
    int id = *(int *)arg;
    sprintf(sources[id].data, "Data from source %d", id);
    printf("Fetched: %s\n", sources[id].data);
    return NULL;
}

void *process_data(void *arg) {
    int id = *(int *)arg;
    
    pthread_mutex_lock(&result_mutex);
    snprintf(results[id].result, MAX_RESULT_SIZE, "Processed %s", sources[id].data);
    results[id].source_id = id;
    pthread_mutex_unlock(&result_mutex);

    printf("Processed: %s\n", results[id].result);
    return NULL;
}

int main() {
    pthread_t fetch_threads[NUM_SOURCES];
    pthread_t process_threads[NUM_SOURCES];
    int source_ids[NUM_SOURCES];

    // Initialize the mutex
    pthread_mutex_init(&result_mutex, NULL);

    // Create threads to fetch data from sources
    for (int i = 0; i < NUM_SOURCES; i++) {
        source_ids[i] = i;
        if (pthread_create(&fetch_threads[i], NULL, fetch_data, &source_ids[i]) != 0) {
            perror("Failed to create fetch thread");
            return 1;
        }
    }

    // Wait for all fetch threads to finish
    for (int i = 0; i < NUM_SOURCES; i++) {
        pthread_join(fetch_threads[i], NULL);
    }

    // Create threads to process fetched data
    for (int i = 0; i < NUM_SOURCES; i++) {
        if (pthread_create(&process_threads[i], NULL, process_data, &source_ids[i]) != 0) {
            perror("Failed to create process thread");
            return 1;
        }
    }

    // Wait for all process threads to finish
    for (int i = 0; i < NUM_SOURCES; i++) {
        pthread_join(process_threads[i], NULL);
    }

    // Display final results
    printf("\nFinal Results:\n");
    for (int i = 0; i < NUM_SOURCES; i++) {
        printf("Result from source %d: %s\n", results[i].source_id, results[i].result);
    }

    // Clean up the mutex
    pthread_mutex_destroy(&result_mutex);

    return 0;
}