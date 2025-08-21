//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100
#define NUM_THREADS 3

// Function prototypes
void *sanitize_input(void *input);
void to_lowercase(char *str);
void remove_special_characters(char *str);

pthread_mutex_t lock;

typedef struct {
    char raw_input[MAX_INPUT_LENGTH];
    char sanitized_output[MAX_INPUT_LENGTH];
} InputData;

int main() {
    pthread_t threads[NUM_THREADS];
    InputData inputs[NUM_THREADS];
    
    // Initialize the mutex
    pthread_mutex_init(&lock, NULL);
    
    // Gather inputs from users
    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Enter input for thread %d (max %d characters): ", i + 1, MAX_INPUT_LENGTH - 1);
        fgets(inputs[i].raw_input, MAX_INPUT_LENGTH, stdin);
        // Remove newline character
        inputs[i].raw_input[strcspn(inputs[i].raw_input, "\n")] = '\0';
        
        // Create a thread to sanitize the input
        pthread_create(&threads[i], NULL, sanitize_input, (void*)&inputs[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display sanitized inputs
    printf("\nSanitized Outputs:\n");
    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d: %s\n", i + 1, inputs[i].sanitized_output);
    }

    // Clean up mutex
    pthread_mutex_destroy(&lock);
    
    return 0;
}

// Function to sanitize the input
void *sanitize_input(void *input) {
    InputData *data = (InputData *)input;

    // Lock mutex to ensure thread safety
    pthread_mutex_lock(&lock);

    // Convert to lowercase
    to_lowercase(data->raw_input);

    // Remove special characters
    remove_special_characters(data->raw_input);

    // Copy sanitized result to output
    strncpy(data->sanitized_output, data->raw_input, MAX_INPUT_LENGTH);

    // Unlock mutex
    pthread_mutex_unlock(&lock);

    return NULL;
}

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to remove special characters from string
void remove_special_characters(char *str) {
    int j = 0;
    char temp[MAX_INPUT_LENGTH];

    for (int i = 0; str[i]; i++) {
        if (isalnum(str[i]) || isspace(str[i])) {
            temp[j++] = str[i];
        }
    }
    temp[j] = '\0';
    
    // Copy sanitized string back
    strncpy(str, temp, MAX_INPUT_LENGTH);
}