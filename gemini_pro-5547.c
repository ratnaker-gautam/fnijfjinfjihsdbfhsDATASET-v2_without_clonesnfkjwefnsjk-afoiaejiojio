//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Global variable to store the current temperature
float temperature;

// Mutex to protect the global variable
pthread_mutex_t temperature_mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable to wait for the temperature to change
pthread_cond_t temperature_cond = PTHREAD_COND_INITIALIZER;

// Thread function to read the temperature from a sensor
void *temperature_reader(void *arg)
{
    while (1)
    {
        // Simulate reading the temperature from a sensor
        temperature = rand() % 100;

        // Acquire the mutex to protect the global variable
        pthread_mutex_lock(&temperature_mutex);

        // Signal that the temperature has changed
        pthread_cond_signal(&temperature_cond);

        // Release the mutex
        pthread_mutex_unlock(&temperature_mutex);

        // Sleep for a second
        sleep(1);
    }

    return NULL;
}

// Thread function to monitor the temperature and print it
void *temperature_monitor(void *arg)
{
    while (1)
    {
        // Acquire the mutex to protect the global variable
        pthread_mutex_lock(&temperature_mutex);

        // Wait for the temperature to change
        pthread_cond_wait(&temperature_cond, &temperature_mutex);

        // Release the mutex
        pthread_mutex_unlock(&temperature_mutex);

        // Print the temperature
        printf("Temperature: %.2f degrees Celsius\n", temperature);
    }

    return NULL;
}

int main()
{
    // Create the temperature reader thread
    pthread_t temperature_reader_thread;
    pthread_create(&temperature_reader_thread, NULL, temperature_reader, NULL);

    // Create the temperature monitor thread
    pthread_t temperature_monitor_thread;
    pthread_create(&temperature_monitor_thread, NULL, temperature_monitor, NULL);

    // Join the threads
    pthread_join(temperature_reader_thread, NULL);
    pthread_join(temperature_monitor_thread, NULL);

    return 0;
}