//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int weatherType;
} weather_data_t;

weather_data_t currentWeather;

void initWeather() {
    currentWeather.temperature = (int)(rand() % 100) + 20;
    currentWeather.humidity = (int)(rand() % 100) + 50;
    currentWeather.windSpeed = (int)(rand() % 100) + 5;
    currentWeather.weatherType = (int)(rand() % 5) + 1;
}

void updateWeather() {
    switch (currentWeather.weatherType) {
        case 1:
            currentWeather.temperature += (int)(rand() % 10) - 5;
            break;
        case 2:
            currentWeather.humidity += (int)(rand() % 10) - 5;
            break;
        case 3:
            currentWeather.windSpeed += (int)(rand() % 10) - 5;
            break;
        case 4:
            currentWeather.temperature -= (int)(rand() % 10) - 5;
            break;
        case 5:
            currentWeather.humidity -= (int)(rand() % 10) - 5;
            break;
    }
}

void drawWeather() {
    printf("Current Weather: %s\n", currentWeather.weatherType == 1 ? "Sunny" : "Rainy");
    printf("Temperature: %d°C\n", currentWeather.temperature);
    printf("Humidity: %d%%\n", currentWeather.humidity);
    printf("Wind Speed: %d km/h\n", currentWeather.windSpeed);
}

int main() {
    initWeather();

    while (1) {
        updateWeather();
        drawWeather();
        sleep(1);
    }

    return 0;
}