//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_LINES 1000000

// The shared log file
FILE *logfile;

// The shared count of lines processed
int line_count = 0;

// Mutex to protect the shared count
pthread_mutex_t count_mutex = PTHREAD_MUTEX_INITIALIZER;

// Thread function to process a range of lines in the log file
void *process_lines(void *arg) {
    // Get the range of lines to process
    int start_line = (int)arg;
    int end_line = start_line + NUM_LINES / NUM_THREADS;

    // Process the lines
    for (int i = start_line; i < end_line; i++) {
        // Read the line from the log file
        char line[1024];
        fgets(line, sizeof(line), logfile);

        // Parse the line and extract the relevant information
        // ...

        // Increment the shared count of lines processed
        pthread_mutex_lock(&count_mutex);
        line_count++;
        pthread_mutex_unlock(&count_mutex);
    }

    // Return NULL to indicate success
    return NULL;
}

int main() {
    // Open the log file
    logfile = fopen("logfile.txt", "r");
    if (logfile == NULL) {
        perror("Error opening log file");
        return EXIT_FAILURE;
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, process_lines, (void *)(i * NUM_LINES / NUM_THREADS))) {
            perror("Error creating thread");
            return EXIT_FAILURE;
        }
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL)) {
            perror("Error joining thread");
            return EXIT_FAILURE;
        }
    }

    // Print the total count of lines processed
    printf("Total lines processed: %d\n", line_count);

    // Close the log file
    fclose(logfile);

    // Destroy the mutex
    pthread_mutex_destroy(&count_mutex);

    return EXIT_SUCCESS;
}