//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Log file name
#define LOG_FILE "log.txt"

// Number of threads
#define NUM_THREADS 4

// Thread data structure
typedef struct thread_data {
    int id;
    FILE *log_file;
} thread_data;

// Thread function
void *thread_func(void *arg) {
    thread_data *data = (thread_data *)arg;

    // Read the log file line by line
    char line[256];
    while (fgets(line, sizeof(line), data->log_file) != NULL) {
        // Process the log line
        // ...

        // Print the processed log line
        printf("Thread %d: %s", data->id, line);
    }

    // Close the log file
    fclose(data->log_file);

    return NULL;
}

int main() {
    // Open the log file
    FILE *log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Create thread data structures
    thread_data data[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        data[i].log_file = log_file;
    }

    // Create threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, thread_func, &data[i]) != 0) {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            return EXIT_FAILURE;
        }
    }

    // Close the log file
    fclose(log_file);

    return EXIT_SUCCESS;
}