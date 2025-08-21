//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define BUFFER_SIZE 256
#define NUM_THREADS 2

// Structure to hold the input and output
typedef struct {
    char input[BUFFER_SIZE];
    char sanitized_output[BUFFER_SIZE];
} InputData;

// Function to sanitize user input
void* sanitize_input(void* arg) {
    InputData* data = (InputData*)arg;

    // Sanitize the input
    int j = 0;
    for (int i = 0; i < strlen(data->input); i++) {
        // Allow only alphanumeric characters and spaces
        if (isalnum(data->input[i]) || isspace(data->input[i])) {
            data->sanitized_output[j++] = data->input[i];
        }
    }
    data->sanitized_output[j] = '\0'; // Null-terminate the sanitized string

    return NULL;
}

// Function to display sanitized output
void* display_output(void* arg) {
    InputData* data = (InputData*)arg;

    // Wait for a moment to ensure input sanitization is completed
    sleep(1); 
    printf("Sanitized Output: %s\n", data->sanitized_output);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    InputData data;
    
    printf("Enter a string for sanitization (max %d characters): ", BUFFER_SIZE - 1);
    fgets(data.input, sizeof(data.input), stdin);
    
    // Remove newline character from input if present
    size_t len = strlen(data.input);
    if (len > 0 && data.input[len - 1] == '\n') {
        data.input[len - 1] = '\0';
    }

    // Create threads for sanitization and output display
    if (pthread_create(&threads[0], NULL, sanitize_input, (void*)&data) != 0) {
        perror("Failed to create sanitize_input thread");
        return EXIT_FAILURE;
    }

    if (pthread_create(&threads[1], NULL, display_output, (void*)&data) != 0) {
        perror("Failed to create display_output thread");
        return EXIT_FAILURE;
    }

    // Wait for both threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return EXIT_SUCCESS;
}