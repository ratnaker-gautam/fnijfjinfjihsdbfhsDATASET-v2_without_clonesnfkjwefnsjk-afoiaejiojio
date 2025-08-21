//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Weather data structure
typedef struct {
    float temperature;
    float humidity;
    float wind_speed;
} weather_data;

// Thread function to simulate weather changes
void *weather_update(void *arg) {
    weather_data *weather = (weather_data *)arg;
    
    // Seed random number generator
    srand(time(NULL));
    
    // Update weather data in an infinite loop
    while (1) {
        // Generate random weather changes
        float delta_temperature = (rand() % 10) * 0.1f;
        float delta_humidity = (rand() % 10) * 0.1f;
        float delta_wind_speed = (rand() % 10) * 0.1f;
        
        // Apply random changes to weather data
        weather->temperature += delta_temperature;
        weather->humidity += delta_humidity;
        weather->wind_speed += delta_wind_speed;
        
        // Sleep for a random amount of time
        sleep((rand() % 5) + 1);
    }
    
    return NULL;
}

// Thread function to display weather data
void *weather_display(void *arg) {
    weather_data *weather = (weather_data *)arg;
    
    // Loop forever and display weather data
    while (1) {
        printf("Temperature: %.1f°C\n", weather->temperature);
        printf("Humidity: %.1f%%\n", weather->humidity);
        printf("Wind speed: %.1f m/s\n\n", weather->wind_speed);
        
        // Sleep for 1 second
        sleep(1);
    }
    
    return NULL;
}

int main() {
    // Create weather data
    weather_data weather = {
        .temperature = 20.0f,
        .humidity = 50.0f,
        .wind_speed = 5.0f
    };
    
    // Create threads
    pthread_t update_thread, display_thread;
    
    // Create thread to simulate weather changes
    pthread_create(&update_thread, NULL, weather_update, &weather);
    
    // Create thread to display weather data
    pthread_create(&display_thread, NULL, weather_display, &weather);
    
    // Join threads
    pthread_join(update_thread, NULL);
    pthread_join(display_thread, NULL);
    
    return 0;
}