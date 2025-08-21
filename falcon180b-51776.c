//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_TEMP -20
#define MAX_TEMP 50
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

#define NUM_DAYS 7
#define NUM_HOURS 24

typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
} WeatherData;

void generate_weather_data(WeatherData *data) {
    srand(time(NULL));
    data->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    data->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    data->wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
}

void print_weather_data(const WeatherData *data) {
    printf("Temperature: %d°C\n", data->temperature);
    printf("Humidity: %d%%\n", data->humidity);
    printf("Wind Speed: %d m/s\n", data->wind_speed);
}

int main() {
    WeatherData weather_data[NUM_DAYS][NUM_HOURS];
    int i, j;

    // Generate random weather data for each day and hour
    for (i = 0; i < NUM_DAYS; i++) {
        for (j = 0; j < NUM_HOURS; j++) {
            generate_weather_data(&weather_data[i][j]);
        }
    }

    // Print weather data for each day and hour
    for (i = 0; i < NUM_DAYS; i++) {
        for (j = 0; j < NUM_HOURS; j++) {
            print_weather_data(&weather_data[i][j]);
        }
    }

    return 0;
}