//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25

typedef struct {
    int temperature;
    int humidity;
    int pressure;
    int wind_speed;
    int cloud_cover;
} weather_data_t;

weather_data_t current_weather;

void init_weather(void) {
    current_weather.temperature = (rand() % 30) + 20;
    current_weather.humidity = (rand() % 100) + 50;
    current_weather.pressure = (rand() % 1000) + 800;
    current_weather.wind_speed = (rand() % 10) + 5;
    current_weather.cloud_cover = (rand() % 10) + 5;
}

void update_weather(void) {
    current_weather.temperature += (rand() % 5) - 2;
    current_weather.humidity += (rand() % 5) - 2;
    current_weather.pressure += (rand() % 5) - 2;
    current_weather.wind_speed += (rand() % 5) - 2;
    current_weather.cloud_cover += (rand() % 5) - 2;
}

void draw_weather(void) {
    printf("Current Weather: \n");
    printf("Temperature: %d°C\n", current_weather.temperature);
    printf("Humidity: %d%%\n", current_weather.humidity);
    printf("Pressure: %d hPa\n", current_weather.pressure);
    printf("Wind Speed: %d m/s\n", current_weather.wind_speed);
    printf("Cloud Cover: %d%%\n", current_weather.cloud_cover);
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