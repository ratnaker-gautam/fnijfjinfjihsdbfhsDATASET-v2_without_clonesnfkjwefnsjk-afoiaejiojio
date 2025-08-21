//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define NUM_THREADS 4

typedef struct {
    char input[MAX_INPUT_SIZE];
    char sanitized[MAX_INPUT_SIZE];
    int thread_id;
} ThreadData;

void *sanitize_input(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    char *input = data->input;
    char *sanitized = data->sanitized;
    int j = 0;

    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_SIZE; i++) {
        // Allow only alphanumeric characters and some safe delimiters
        if (isalnum(input[i]) || input[i] == ' ' || input[i] == '-' || input[i] == '_') {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
    printf("Thread %d: Sanitized input: '%s'\n", data->thread_id, sanitized);
    return NULL;
}

bool validate_input(const char *input) {
    // Simple validation: Check if the input is not empty
    return (input != NULL && strlen(input) > 0);
}

void *input_thread(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    printf("Thread %d: Enter your input: ", data->thread_id);
    fgets(data->input, MAX_INPUT_SIZE, stdin);
    data->input[strcspn(data->input, "\n")] = 0; // Remove newline character

    if (validate_input(data->input)) {
        sanitize_input(data);
    } else {
        printf("Thread %d: Invalid input. Please try again.\n", data->thread_id);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    // Create threads for user input
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        pthread_create(&threads[i], NULL, input_thread, &thread_data[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have completed their execution.\n");
    return 0;
}