//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 30
#define MIN_TEMP 0
#define SPEED_FACTOR 2

typedef struct {
    int temperature;
    int humidity;
} weather_data_t;

weather_data_t current_weather;
weather_data_t forecast[3];

void init_weather() {
    current_weather.temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
    current_weather.humidity = (rand() % 100);

    for (int i = 0; i < 3; i++) {
        forecast[i].temperature = current_weather.temperature;
        forecast[i].humidity = current_weather.humidity;
    }
}

void update_weather() {
    for (int i = 0; i < 3; i++) {
        forecast[i].temperature += (rand() % SPEED_FACTOR) - SPEED_FACTOR / 2;
        forecast[i].humidity += (rand() % 10) - 5;
    }
}

void print_weather() {
    printf("Current Weather: \n");
    printf("Temperature: %d\n", current_weather.temperature);
    printf("Humidity: %d%%\n", current_weather.humidity);

    printf("Forecast: \n");
    for (int i = 0; i < 3; i++) {
        printf("Temperature: %d\n", forecast[i].temperature);
        printf("Humidity: %d%%\n", forecast[i].humidity);
    }
}

int main() {
    init_weather();

    for (int i = 0; i < 100; i++) {
        update_weather();
        print_weather();
    }

    return 0;
}