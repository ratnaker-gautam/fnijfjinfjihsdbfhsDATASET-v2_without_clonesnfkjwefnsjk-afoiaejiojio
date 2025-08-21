//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Global variables
float temperature;
pthread_mutex_t temperature_lock;
pthread_cond_t temperature_updated;

// Thread function to read temperature from sensor
void *read_temperature(void *arg) {
    while (1) {
        // Read temperature from sensor
        temperature = 20.0 + (rand() % 10) / 10.0;

        // Lock the temperature mutex
        pthread_mutex_lock(&temperature_lock);

        // Update the temperature variable
        temperature = temperature;

        // Signal that the temperature has been updated
        pthread_cond_signal(&temperature_updated);

        // Unlock the temperature mutex
        pthread_mutex_unlock(&temperature_lock);

        // Sleep for a random amount of time
        sleep(rand() % 10);
    }

    return NULL;
}

// Thread function to print the temperature
void *print_temperature(void *arg) {
    while (1) {
        // Lock the temperature mutex
        pthread_mutex_lock(&temperature_lock);

        // Wait for the temperature to be updated
        pthread_cond_wait(&temperature_updated, &temperature_lock);

        // Print the temperature
        printf("Temperature: %.1f\n", temperature);

        // Unlock the temperature mutex
        pthread_mutex_unlock(&temperature_lock);

        // Sleep for a random amount of time
        sleep(rand() % 5);
    }

    return NULL;
}

int main() {
    // Initialize the temperature mutex and condition variable
    pthread_mutex_init(&temperature_lock, NULL);
    pthread_cond_init(&temperature_updated, NULL);

    // Create the threads
    pthread_t read_temperature_thread;
    pthread_t print_temperature_thread;
    pthread_create(&read_temperature_thread, NULL, read_temperature, NULL);
    pthread_create(&print_temperature_thread, NULL, print_temperature, NULL);

    // Join the threads
    pthread_join(read_temperature_thread, NULL);
    pthread_join(print_temperature_thread, NULL);

    // Destroy the temperature mutex and condition variable
    pthread_mutex_destroy(&temperature_lock);
    pthread_cond_destroy(&temperature_updated);

    return 0;
}