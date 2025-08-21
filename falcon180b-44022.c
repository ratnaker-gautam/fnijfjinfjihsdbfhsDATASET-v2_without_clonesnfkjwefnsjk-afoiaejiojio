//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MIN_TEMP -50
#define MAX_TEMP 50
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100
#define MIN_SUN_HOURS 0
#define MAX_SUN_HOURS 24

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int sunHours;
} Weather;

void generateWeather(Weather* weather, int day) {
    int temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    int humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    int windSpeed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    int sunHours = rand() % (MAX_SUN_HOURS - MIN_SUN_HOURS + 1) + MIN_SUN_HOURS;

    weather->temperature = temp;
    weather->humidity = humidity;
    weather->windSpeed = windSpeed;
    weather->sunHours = sunHours;
}

int main() {
    srand(time(NULL));

    Weather weather[MAX_DAYS];
    int numDays = rand() % MAX_DAYS + 1;

    for (int i = 0; i < numDays; i++) {
        generateWeather(&weather[i], i);
    }

    for (int i = 0; i < numDays; i++) {
        printf("Day %d:\n", i);
        printf("Temperature: %d degrees\n", weather[i].temperature);
        printf("Humidity: %d%%\n", weather[i].humidity);
        printf("Wind speed: %d mph\n", weather[i].windSpeed);
        printf("Sun hours: %d hours\n\n", weather[i].sunHours);
    }

    return 0;
}