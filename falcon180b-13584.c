//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TEMP_MIN -20
#define TEMP_MAX 40
#define HUMIDITY_MIN 0
#define HUMIDITY_MAX 100

#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

typedef struct {
    int temperature;
    int humidity;
    int weather;
} Weather;

void init_weather(Weather *weather) {
    weather->temperature = rand() % (TEMP_MAX - TEMP_MIN + 1) + TEMP_MIN;
    weather->humidity = rand() % (HUMIDITY_MAX - HUMIDITY_MIN + 1) + HUMIDITY_MIN;
    weather->weather = rand() % 4;
}

void print_weather(Weather weather) {
    printf("Temperature: %d°C\n", weather.temperature);
    printf("Humidity: %d%%\n", weather.humidity);

    switch (weather.weather) {
        case SUNNY:
            printf("Weather: Sunny\n");
            break;
        case CLOUDY:
            printf("Weather: Cloudy\n");
            break;
        case RAINY:
            printf("Weather: Rainy\n");
            break;
        case SNOWY:
            printf("Weather: Snowy\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    Weather weather;
    init_weather(&weather);

    while (1) {
        print_weather(weather);
        printf("\n");

        weather.temperature += rand() % 3 - 1;
        if (weather.temperature < TEMP_MIN) {
            weather.temperature = TEMP_MIN;
        } else if (weather.temperature > TEMP_MAX) {
            weather.temperature = TEMP_MAX;
        }

        weather.humidity += rand() % 3 - 1;
        if (weather.humidity < HUMIDITY_MIN) {
            weather.humidity = HUMIDITY_MIN;
        } else if (weather.humidity > HUMIDITY_MAX) {
            weather.humidity = HUMIDITY_MAX;
        }

        weather.weather = (weather.weather + 1) % 4;

        sleep(1);
    }

    return 0;
}