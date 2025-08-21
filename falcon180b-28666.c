//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_HOURS 24
#define MAX_MINUTES 60
#define MAX_SECONDS 60

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int precipitation;
} Weather;

void generateRandomWeather(Weather *weather) {
    weather->temperature = rand() % 40 + 1;
    weather->humidity = rand() % 100;
    weather->windSpeed = rand() % 20 + 1;
    weather->precipitation = rand() % 3;
}

void printWeather(Weather weather) {
    printf("Temperature: %d degrees Celsius\n", weather.temperature);
    printf("Humidity: %d%%\n", weather.humidity);
    printf("Wind Speed: %d km/h\n", weather.windSpeed);
    if (weather.precipitation == 0) {
        printf("Precipitation: None\n");
    } else if (weather.precipitation == 1) {
        printf("Precipitation: Light rain\n");
    } else {
        printf("Precipitation: Heavy rain\n");
    }
}

int main() {
    srand(time(NULL));

    Weather weather;
    int days = 0;

    while (days < MAX_DAYS) {
        generateRandomWeather(&weather);
        printWeather(weather);
        printf("\n");

        days++;
        int hours = rand() % MAX_HOURS;
        int minutes = rand() % MAX_MINUTES;
        int seconds = rand() % MAX_SECONDS;

        printf("Simulating %d days, %d:%d:%d...\n", days, hours, minutes, seconds);
        sleep(seconds);
    }

    return 0;
}