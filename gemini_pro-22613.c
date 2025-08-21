//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: asynchronous
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 4

typedef struct {
    double temperature;
    double humidity;
    double pressure;
} weather_data_t;

typedef struct {
    bool running;
    weather_data_t data;
    pthread_mutex_t lock;
    pthread_cond_t cond;
} weather_station_t;

weather_station_t weather_station;

void* weather_simulation_thread(void* arg) {
    while (weather_station.running) {
        // Generate random weather data
        weather_station.data.temperature = (rand() % 100) / 10.0;
        weather_station.data.humidity = (rand() % 100) / 100.0;
        weather_station.data.pressure = (rand() % 1000) / 10.0;

        // Lock the weather station data
        pthread_mutex_lock(&weather_station.lock);

        // Signal that new weather data is available
        pthread_cond_signal(&weather_station.cond);

        // Unlock the weather station data
        pthread_mutex_unlock(&weather_station.lock);

        // Sleep for a random amount of time
        usleep((rand() % 1000) * 1000);
    }

    return NULL;
}

void* weather_display_thread(void* arg) {
    while (weather_station.running) {
        // Lock the weather station data
        pthread_mutex_lock(&weather_station.lock);

        // Wait for new weather data to become available
        pthread_cond_wait(&weather_station.cond, &weather_station.lock);

        // Unlock the weather station data
        pthread_mutex_unlock(&weather_station.lock);

        // Display the weather data
        printf("Temperature: %.1f°C\n", weather_station.data.temperature);
        printf("Humidity: %.0f%%\n", weather_station.data.humidity * 100);
        printf("Pressure: %.1f hPa\n\n", weather_station.data.pressure);
    }

    return NULL;
}

int main() {
    // Initialize the weather station
    weather_station.running = true;
    weather_station.data.temperature = 0.0;
    weather_station.data.humidity = 0.0;
    weather_station.data.pressure = 0.0;
    pthread_mutex_init(&weather_station.lock, NULL);
    pthread_cond_init(&weather_station.cond, NULL);

    // Create the weather simulation thread
    pthread_t weather_simulation_thread_id;
    pthread_create(&weather_simulation_thread_id, NULL, weather_simulation_thread, NULL);

    // Create the weather display thread
    pthread_t weather_display_thread_id;
    pthread_create(&weather_display_thread_id, NULL, weather_display_thread, NULL);

    // Join the weather simulation and display threads
    pthread_join(weather_simulation_thread_id, NULL);
    pthread_join(weather_display_thread_id, NULL);

    // Destroy the weather station data lock and condition variable
    pthread_mutex_destroy(&weather_station.lock);
    pthread_cond_destroy(&weather_station.cond);

    return 0;
}