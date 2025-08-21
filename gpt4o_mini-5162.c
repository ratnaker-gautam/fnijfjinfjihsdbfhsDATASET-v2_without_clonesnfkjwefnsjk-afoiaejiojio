//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_INPUT_SIZE 256
#define SANITIZED_INPUT_SIZE 256

// Structure to hold the input and the sanitized output
typedef struct {
    char input[MAX_INPUT_SIZE];
    char sanitized[SANITIZED_INPUT_SIZE];
} InputData;

// Function to sanitize input
void* sanitize_input(void* arg) {
    InputData* data = (InputData*)arg;
    char* p = data->input;
    char* q = data->sanitized;
    
    // Simple sanitization: remove any non-alphanumeric characters
    while (*p) {
        if (isalnum((unsigned char)*p)) {
            *q++ = *p; // Copy valid character
        }
        p++;
    }
    *q = '\0'; // Null-terminate the sanitized string

    return NULL;
}

// Function to prompt for user input
void* get_user_input(void* arg) {
    InputData* data = (InputData*)arg;
    printf("Enter a string to sanitize: ");
    fgets(data->input, MAX_INPUT_SIZE, stdin);
    
    // Remove the newline character from the input, if present
    size_t len = strlen(data->input);
    if (len > 0 && data->input[len - 1] == '\n') {
        data->input[len - 1] = '\0';
    }

    return NULL;
}

int main() {
    pthread_t input_thread, sanitize_thread;
    InputData data;

    while (1) {
        // Create a new thread to get user input
        if (pthread_create(&input_thread, NULL, get_user_input, &data) != 0) {
            perror("Failed to create input thread");
            exit(EXIT_FAILURE);
        }

        // Wait for input thread to finish
        pthread_join(input_thread, NULL);

        // Create a new thread to sanitize the input
        if (pthread_create(&sanitize_thread, NULL, sanitize_input, &data) != 0) {
            perror("Failed to create sanitize thread");
            exit(EXIT_FAILURE);
        }
        
        // Wait for the sanitize thread to finish
        pthread_join(sanitize_thread, NULL);

        // Print out the sanitized input
        printf("Sanitized Output: %s\n", data.sanitized);
        
        // Ask if the user wants to continue
        char choice;
        printf("Do you want to sanitize another string? (y/n): ");
        scanf(" %c", &choice);
        getchar(); // To consume the newline character left by scanf

        if (choice != 'y') {
            break;
        }
    }

    return 0;
}