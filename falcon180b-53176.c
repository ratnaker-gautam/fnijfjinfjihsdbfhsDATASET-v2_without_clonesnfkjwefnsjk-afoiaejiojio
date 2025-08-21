//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 7
#define NUM_HOURS 24
#define NUM_MINUTES 60
#define NUM_SECONDS 60

typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    THUNDERSTORM
} WeatherType;

typedef struct {
    int temperature;
    WeatherType weather;
} Weather;

void generateWeather(Weather *weather, int day) {
    int temperature = rand() % 90 + 10; // Random temperature between 10 and 100 degrees
    switch (day) {
        case 1:
        case 2:
        case 3:
            weather->weather = SUNNY;
            break;
        case 4:
        case 5:
            weather->weather = CLOUDY;
            break;
        case 6:
        case 7:
            weather->weather = RAINY;
            break;
        default:
            weather->weather = THUNDERSTORM;
            break;
    }
    weather->temperature = temperature;
}

void printWeather(Weather weather) {
    switch (weather.weather) {
        case SUNNY:
            printf("Sunny with a temperature of %d degrees\n", weather.temperature);
            break;
        case CLOUDY:
            printf("Cloudy with a temperature of %d degrees\n", weather.temperature);
            break;
        case RAINY:
            printf("Rainy with a temperature of %d degrees\n", weather.temperature);
            break;
        case THUNDERSTORM:
            printf("Thunderstorm with a temperature of %d degrees\n", weather.temperature);
            break;
    }
}

int main() {
    srand(time(NULL));

    Weather weather[NUM_DAYS];

    for (int i = 0; i < NUM_DAYS; i++) {
        generateWeather(&weather[i], i + 1); // Generate weather for each day
        printWeather(weather[i]); // Print weather for each day
    }

    return 0;
}