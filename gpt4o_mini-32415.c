//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_INPUT_LENGTH 256
#define NUM_THREADS 2

// Global shared structure for input and sanitizer result
typedef struct {
    char raw_input[MAX_INPUT_LENGTH];
    char sanitized_output[MAX_INPUT_LENGTH];
} SharedData;

SharedData shared_data;

// Lock for thread synchronization
pthread_mutex_t lock;

// Function to sanitize input
void* sanitize_input(void* arg) {
    pthread_mutex_lock(&lock);
    
    // For demonstration purposes, we'll simply remove digits from the input
    size_t j = 0;
    for (size_t i = 0; i < strlen(shared_data.raw_input); i++) {
        if (!isdigit(shared_data.raw_input[i])) {
            shared_data.sanitized_output[j++] = shared_data.raw_input[i];
        }
    }
    shared_data.sanitized_output[j] = '\0'; // Null-terminate the sanitized string
    
    printf("Sanitized Output: %s\n", shared_data.sanitized_output);
    pthread_mutex_unlock(&lock);
    return NULL;
}

void* get_user_input(void* arg) {
    printf("Enter a string (max %d characters): ", MAX_INPUT_LENGTH - 1);
    fgets(shared_data.raw_input, MAX_INPUT_LENGTH, stdin);
    
    // Remove newline character if present
    size_t len = strlen(shared_data.raw_input);
    if (len > 0 && shared_data.raw_input[len - 1] == '\n') {
        shared_data.raw_input[len - 1] = '\0';
    }
    
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ret;

    // Initialize mutex lock
    if (pthread_mutex_init(&lock, NULL) != 0) {
        perror("Mutex initialization failed");
        return EXIT_FAILURE;
    }

    // Creating thread to get user input
    ret = pthread_create(&threads[0], NULL, get_user_input, NULL);
    if (ret) {
        perror("Error creating input thread");
        return EXIT_FAILURE;
    }

    // Wait for user input thread to finish
    pthread_join(threads[0], NULL);
    
    // Creating thread to sanitize input
    ret = pthread_create(&threads[1], NULL, sanitize_input, NULL);
    if (ret) {
        perror("Error creating sanitize thread");
        return EXIT_FAILURE;
    }

    // Wait for sanitize thread to finish
    pthread_join(threads[1], NULL);

    // Cleanup mutex
    pthread_mutex_destroy(&lock);

    return EXIT_SUCCESS;
}