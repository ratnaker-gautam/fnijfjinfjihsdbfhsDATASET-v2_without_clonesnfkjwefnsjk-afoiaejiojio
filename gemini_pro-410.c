//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

// Define the weather data struct
typedef struct weather_data {
    double temperature;
    double humidity;
    double wind_speed;
    double rainfall;
} weather_data;

// Define the weather simulation function
void *weather_simulation(void *arg) {
    // Get the weather data struct
    weather_data *data = (weather_data *)arg;

    // Initialize the random number generator
    srand(time(NULL));

    // Simulate the weather data
    while (1) {
        // Update the temperature
        data->temperature += (rand() % 10) / 10.0;

        // Update the humidity
        data->humidity += (rand() % 10) / 10.0;

        // Update the wind speed
        data->wind_speed += (rand() % 10) / 10.0;

        // Update the rainfall
        data->rainfall += (rand() % 10) / 10.0;

        // Sleep for 1 second
        sleep(1);
    }

    return NULL;
}

// Define the main function
int main() {
    // Create the weather data struct
    weather_data data;

    // Create the weather simulation thread
    pthread_t thread;
    pthread_create(&thread, NULL, weather_simulation, &data);

    // Print the weather data
    while (1) {
        printf("Temperature: %.1f\n", data.temperature);
        printf("Humidity: %.1f\n", data.humidity);
        printf("Wind speed: %.1f\n", data.wind_speed);
        printf("Rainfall: %.1f\n", data.rainfall);

        sleep(1);
    }

    // Join the weather simulation thread
    pthread_join(thread, NULL);

    return 0;
}