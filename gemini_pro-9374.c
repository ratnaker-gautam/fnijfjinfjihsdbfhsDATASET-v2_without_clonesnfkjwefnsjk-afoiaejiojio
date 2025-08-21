//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Mutex to protect shared data
pthread_mutex_t mutex;

// Condition variable to signal when data is ready
pthread_cond_t cond;

// Shared data
char input[1024];
int input_ready = 0;

// Thread function to get user input
void *get_input(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for the condition variable to be signaled
        while (!input_ready) {
            pthread_cond_wait(&cond, &mutex);
        }

        // Get the user input
        fgets(input, sizeof(input), stdin);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Signal the condition variable
        pthread_cond_signal(&cond);
    }

    return NULL;
}

// Thread function to sanitize user input
void *sanitize_input(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for the condition variable to be signaled
        while (!input_ready) {
            pthread_cond_wait(&cond, &mutex);
        }

        // Sanitize the user input
        for (int i = 0; i < strlen(input); i++) {
            if (input[i] < 'a' || input[i] > 'z') {
                input[i] = '\0';
            }
        }

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Signal the condition variable
        pthread_cond_signal(&cond);
    }

    return NULL;
}

int main() {
    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create the threads
    pthread_t thread1, thread2;
    pthread_create(&thread1, NULL, get_input, NULL);
    pthread_create(&thread2, NULL, sanitize_input, NULL);

    // Join the threads
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    // Print the sanitized user input
    printf("%s", input);

    return 0;
}