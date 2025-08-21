//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define NUM_THREADS 5

typedef struct {
    char input[MAX_INPUT_LENGTH];
    int thread_id;
} thread_data;

void *sanitize_input(void *arg) {
    thread_data *data = (thread_data *)arg;
    char sanitized[MAX_INPUT_LENGTH];
    int j = 0;

    // Sanitizing input by removing non-alphanumeric characters
    for (int i = 0; data->input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        if (isalnum(data->input[i])) {
            sanitized[j++] = data->input[i];
        }
    }
    sanitized[j] = '\0';

    // Print the sanitized input along with thread id
    printf("Thread %d: Original: '%s' | Sanitized: '%s'\n", data->thread_id, data->input, sanitized);
    pthread_exit(NULL);
}

void get_input(char *buffer) {
    // Prompt user for input
    printf("Enter a string (max %d characters): ", MAX_INPUT_LENGTH - 1);
    fgets(buffer, MAX_INPUT_LENGTH, stdin);
    
    // Remove trailing newline character read by fgets
    buffer[strcspn(buffer, "\n")] = 0; 
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data data[NUM_THREADS];
    char input[MAX_INPUT_LENGTH];

    for (int i = 0; i < NUM_THREADS; i++) {
        printf("\n---- Thread %d ----\n", i);
        get_input(input);

        // Prepare thread data
        strncpy(data[i].input, input, MAX_INPUT_LENGTH);
        data[i].input[MAX_INPUT_LENGTH - 1] = '\0'; // Ensure null-termination
        data[i].thread_id = i;

        // Create a new thread
        int rc = pthread_create(&threads[i], NULL, sanitize_input, (void *)&data[i]);
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread %d, %d\n", i, rc);
            exit(-1);
        }
    }

    // Join threads back
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nAll threads completed.\n");
    return 0;
}