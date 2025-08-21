//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to protect shared data
pthread_mutex_t mutex;

// Condition variable to wait for conversion to complete
pthread_cond_t cond;

// Shared data
double fahrenheit;
double celsius;
int conversion_complete = 0;

// Function to convert Fahrenheit to Celsius
void *convert_fahrenheit_to_celsius(void *arg) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Convert Fahrenheit to Celsius
    celsius = (fahrenheit - 32) * 5 / 9;

    // Set the conversion complete flag
    conversion_complete = 1;

    // Signal the condition variable
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Create the threads
    pthread_t threads[2];

    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create the first thread to read Fahrenheit temperature
    pthread_create(&threads[0], NULL, convert_fahrenheit_to_celsius, NULL);

    // Create the second thread to wait for conversion and print the result
    pthread_create(&threads[1], NULL, convert_fahrenheit_to_celsius, NULL);

    // Wait for the threads to complete
    for (int i = 0; i < 2; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the converted temperature
    printf("Celsius: %.2f\n", celsius);

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}