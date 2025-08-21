//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_READINGS 5
#define TEMP_CHANGE_INTERVAL 2
#define HUMIDITY_CHANGE_INTERVAL 3
#define WIND_SPEED_CHANGE_INTERVAL 4

pthread_mutex_t weather_mutex;
float temperature, humidity, wind_speed;

void* update_temperature(void* args) {
    while (1) {
        sleep(TEMP_CHANGE_INTERVAL);
        pthread_mutex_lock(&weather_mutex);
        temperature = (rand() % 351 - 150) / 10.0f; // Random temperature from -15.0 to 35.0
        pthread_mutex_unlock(&weather_mutex);
    }
    return NULL;
}

void* update_humidity(void* args) {
    while (1) {
        sleep(HUMIDITY_CHANGE_INTERVAL);
        pthread_mutex_lock(&weather_mutex);
        humidity = rand() % 101; // Random humidity from 0% to 100%
        pthread_mutex_unlock(&weather_mutex);
    }
    return NULL;
}

void* update_wind_speed(void* args) {
    while (1) {
        sleep(WIND_SPEED_CHANGE_INTERVAL);
        pthread_mutex_lock(&weather_mutex);
        wind_speed = rand() % 101; // Random wind speed from 0 to 100 km/h
        pthread_mutex_unlock(&weather_mutex);
    }
    return NULL;
}

void display_weather() {
    while (1) {
        sleep(5); // Display weather every 5 seconds
        pthread_mutex_lock(&weather_mutex);
        printf("Current Weather Conditions:\n");
        printf("Temperature: %.1f °C\n", temperature);
        printf("Humidity: %.1f%%\n", humidity);
        printf("Wind Speed: %.1f km/h\n\n", wind_speed);
        pthread_mutex_unlock(&weather_mutex);
    }
}

int main() {
    srand(time(NULL));
    pthread_t temp_thread, humidity_thread, wind_thread;

    pthread_mutex_init(&weather_mutex, NULL);

    // Create threads for updating weather conditions
    pthread_create(&temp_thread, NULL, update_temperature, NULL);
    pthread_create(&humidity_thread, NULL, update_humidity, NULL);
    pthread_create(&wind_thread, NULL, update_wind_speed, NULL);

    // Display weather conditions in the main thread
    display_weather();

    pthread_join(temp_thread, NULL);
    pthread_join(humidity_thread, NULL);
    pthread_join(wind_thread, NULL);

    pthread_mutex_destroy(&weather_mutex);
    return 0;
}