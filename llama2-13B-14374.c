//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25

typedef struct {
    float temperature;
    float humidity;
    float wind_speed;
} weather_data_t;

weather_data_t current_weather;
weather_data_t forecast[5];

void init_weather(void) {
    current_weather.temperature = (float)rand() / RAND_MAX * 30 - 10;
    current_weather.humidity = (float)rand() / RAND_MAX * 100;
    current_weather.wind_speed = (float)rand() / RAND_MAX * 10 - 5;
}

void update_weather(void) {
    for (int i = 0; i < 5; i++) {
        forecast[i].temperature = current_weather.temperature + (float)rand() / RAND_MAX * 5;
        forecast[i].humidity = current_weather.humidity + (float)rand() / RAND_MAX * 10;
        forecast[i].wind_speed = current_weather.wind_speed + (float)rand() / RAND_MAX * 5;
    }
}

void draw_weather(void) {
    printf("Current Weather: \n");
    printf("Temperature: %5.1f°C\n", current_weather.temperature);
    printf("Humidity: %5.1f%%\n", current_weather.humidity);
    printf("Wind Speed: %5.1f km/h\n", current_weather.wind_speed);

    for (int i = 0; i < 5; i++) {
        printf("Forecast %d: \n", i + 1);
        printf("Temperature: %5.1f°C\n", forecast[i].temperature);
        printf("Humidity: %5.1f%%\n", forecast[i].humidity);
        printf("Wind Speed: %5.1f km/h\n", forecast[i].wind_speed);
    }
}

int main(void) {
    init_weather();

    while (1) {
        update_weather();
        draw_weather();
        sleep(1);
    }

    return 0;
}