//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_HOURS 24
#define MAX_MINUTES 60
#define MAX_SECONDS 60

struct Weather {
    int temperature;
    int humidity;
    int windSpeed;
    int cloudCover;
};

void generateWeather(struct Weather* weather) {
    weather->temperature = rand() % 101; // Temperature between 0 and 100 degrees Celsius
    weather->humidity = rand() % 101; // Humidity between 0 and 100%
    weather->windSpeed = rand() % 101; // Wind speed between 0 and 100 km/h
    weather->cloudCover = rand() % 101; // Cloud cover between 0 and 100%
}

void printWeather(struct Weather weather) {
    printf("Temperature: %d degrees Celsius\n", weather.temperature);
    printf("Humidity: %d%%\n", weather.humidity);
    printf("Wind Speed: %d km/h\n", weather.windSpeed);
    printf("Cloud Cover: %d%%\n", weather.cloudCover);
}

int main() {
    srand(time(NULL));

    struct Weather currentWeather;
    struct Weather forecast[MAX_DAYS];

    for (int i = 0; i < MAX_DAYS; i++) {
        generateWeather(&forecast[i]);
    }

    printf("Current weather:\n");
    printWeather(currentWeather);

    printf("\nWeather forecast for the next %d days:\n", MAX_DAYS);
    for (int i = 0; i < MAX_DAYS; i++) {
        printf("Day %d:\n", i+1);
        printWeather(forecast[i]);
        printf("\n");
    }

    return 0;
}