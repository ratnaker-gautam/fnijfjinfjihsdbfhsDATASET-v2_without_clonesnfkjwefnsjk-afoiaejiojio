//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MIN_TEMP -50
#define MAX_TEMP 50

struct WeatherData {
    int temperature;
    char weather[20];
};

void generateWeather(struct WeatherData *weatherData) {
    int randomTemp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    char *weatherType;

    if (randomTemp >= 0 && randomTemp <= 10) {
        weatherType = "Freezing";
    } else if (randomTemp >= 11 && randomTemp <= 20) {
        weatherType = "Cold";
    } else if (randomTemp >= 21 && randomTemp <= 30) {
        weatherType = "Mild";
    } else if (randomTemp >= 31 && randomTemp <= 40) {
        weatherType = "Warm";
    } else if (randomTemp >= 41 && randomTemp <= 50) {
        weatherType = "Hot";
    } else {
        weatherType = "Unknown";
    }

    snprintf(weatherData->weather, sizeof(weatherData->weather), "%.0f°%s", randomTemp, weatherType);
}

int main() {
    srand(time(NULL));

    struct WeatherData weatherData;
    int day = 1;

    while (day <= MAX_DAYS) {
        generateWeather(&weatherData);
        printf("Day %d: %s\n", day, weatherData.weather);

        if (day % 7 == 0) {
            printf("Weekly average temperature: %.1f°\n", (weatherData.temperature + 0.0) / 7.0);
        }

        day++;
    }

    return 0;
}