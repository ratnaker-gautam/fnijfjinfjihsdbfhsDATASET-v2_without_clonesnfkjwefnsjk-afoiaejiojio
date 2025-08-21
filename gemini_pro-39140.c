//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for protecting critical section
pthread_mutex_t mutex;

// Thread function to convert temperature from Celsius to Fahrenheit
void *convert_to_fahrenheit(void *arg) {
    double celsius;
    double fahrenheit;

    // Get the Celsius temperature from the argument
    celsius = *(double *)arg;

    // Acquire the mutex lock
    pthread_mutex_lock(&mutex);

    // Convert Celsius to Fahrenheit
    fahrenheit = (celsius * 9.0 / 5.0) + 32.0;

    // Release the mutex lock
    pthread_mutex_unlock(&mutex);

    // Print the result
    printf("Celsius: %.2f, Fahrenheit: %.2f\n", celsius, fahrenheit);

    return NULL;
}

// Thread function to convert temperature from Fahrenheit to Celsius
void *convert_to_celsius(void *arg) {
    double fahrenheit;
    double celsius;

    // Get the Fahrenheit temperature from the argument
    fahrenheit = *(double *)arg;

    // Acquire the mutex lock
    pthread_mutex_lock(&mutex);

    // Convert Fahrenheit to Celsius
    celsius = (fahrenheit - 32.0) * 5.0 / 9.0;

    // Release the mutex lock
    pthread_mutex_unlock(&mutex);

    // Print the result
    printf("Fahrenheit: %.2f, Celsius: %.2f\n", fahrenheit, celsius);

    return NULL;
}

int main() {
    pthread_t threads[2];
    double temperatures[] = {20.0, 68.0};

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create the threads
    pthread_create(&threads[0], NULL, convert_to_fahrenheit, &temperatures[0]);
    pthread_create(&threads[1], NULL, convert_to_celsius, &temperatures[1]);

    // Join the threads
    pthread_join(threads[0], NULL);
    pthread_join(threads[1], NULL);

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}