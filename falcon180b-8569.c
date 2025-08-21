//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 7
#define NUM_HOURS_PER_DAY 24
#define NUM_MINUTES_PER_HOUR 60
#define NUM_SECONDS_PER_MINUTE 60
#define NUM_MILLISECONDS_PER_SECOND 1000

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int precipitation;
} WeatherData;

void generateRandomWeatherData(WeatherData *data) {
    data->temperature = rand() % 100;
    data->humidity = rand() % 101;
    data->windSpeed = rand() % 101;
    data->precipitation = rand() % 101;
}

void printWeatherData(WeatherData data) {
    printf("Temperature: %d\n", data.temperature);
    printf("Humidity: %d\n", data.humidity);
    printf("Wind Speed: %d\n", data.windSpeed);
    printf("Precipitation: %d\n", data.precipitation);
}

int main() {
    srand(time(NULL));

    WeatherData weatherData[NUM_DAYS][NUM_HOURS_PER_DAY];

    for (int day = 0; day < NUM_DAYS; day++) {
        for (int hour = 0; hour < NUM_HOURS_PER_DAY; hour++) {
            generateRandomWeatherData(&weatherData[day][hour]);
        }
    }

    for (int day = 0; day < NUM_DAYS; day++) {
        for (int hour = 0; hour < NUM_HOURS_PER_DAY; hour++) {
            printWeatherData(weatherData[day][hour]);
        }
    }

    return 0;
}