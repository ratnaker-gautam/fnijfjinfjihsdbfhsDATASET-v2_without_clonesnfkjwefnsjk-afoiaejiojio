//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
int temperature = 20;  // in Celsius
int humidity = 50;     // in percentage
int wind_speed = 10;   // in km/h

// Mutex for protecting global variables
pthread_mutex_t weather_mutex = PTHREAD_MUTEX_INITIALIZER;

// Thread function to simulate temperature fluctuations
void *temperature_thread(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&weather_mutex);

        // Randomly change the temperature within a range
        temperature += rand() % 5 - 2;

        // Unlock the mutex
        pthread_mutex_unlock(&weather_mutex);

        // Sleep for a while
        sleep(1);
    }

    return NULL;
}

// Thread function to simulate humidity fluctuations
void *humidity_thread(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&weather_mutex);

        // Randomly change the humidity within a range
        humidity += rand() % 10 - 5;

        // Unlock the mutex
        pthread_mutex_unlock(&weather_mutex);

        // Sleep for a while
        sleep(1);
    }

    return NULL;
}

// Thread function to simulate wind speed fluctuations
void *wind_speed_thread(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&weather_mutex);

        // Randomly change the wind speed within a range
        wind_speed += rand() % 5 - 2;

        // Unlock the mutex
        pthread_mutex_unlock(&weather_mutex);

        // Sleep for a while
        sleep(1);
    }

    return NULL;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the threads
    pthread_t temperature_thread_id, humidity_thread_id, wind_speed_thread_id;
    pthread_create(&temperature_thread_id, NULL, temperature_thread, NULL);
    pthread_create(&humidity_thread_id, NULL, humidity_thread, NULL);
    pthread_create(&wind_speed_thread_id, NULL, wind_speed_thread, NULL);

    // Join the threads
    pthread_join(temperature_thread_id, NULL);
    pthread_join(humidity_thread_id, NULL);
    pthread_join(wind_speed_thread_id, NULL);

    return 0;
}