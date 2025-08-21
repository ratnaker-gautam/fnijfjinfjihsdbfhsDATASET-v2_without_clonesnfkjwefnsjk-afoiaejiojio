//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAY_HOURS 24
#define MINUTES_PER_HOUR 60
#define SECONDS_PER_MINUTE 60
#define SECONDS_PER_DAY (DAY_HOURS * MINUTES_PER_HOUR * SECONDS_PER_MINUTE)

typedef struct {
    int temperature;
    int humidity;
    int pressure;
} Weather;

void generate_random_weather(Weather *weather) {
    weather->temperature = rand() % 100;
    weather->humidity = rand() % 100;
    weather->pressure = rand() % 100;
}

void simulate_weather(Weather *current_weather, Weather *next_weather, int hours_diff) {
    int temperature_diff = (current_weather->temperature - next_weather->temperature) / hours_diff;
    int humidity_diff = (current_weather->humidity - next_weather->humidity) / hours_diff;
    int pressure_diff = (current_weather->pressure - next_weather->pressure) / hours_diff;

    for (int i = 0; i < hours_diff; i++) {
        current_weather->temperature += temperature_diff;
        current_weather->humidity += humidity_diff;
        current_weather->pressure += pressure_diff;

        printf("Current weather: Temperature = %d, Humidity = %d, Pressure = %d\n", current_weather->temperature, current_weather->humidity, current_weather->pressure);
        sleep(1);
    }
}

int main() {
    srand(time(NULL));

    Weather current_weather, next_weather;
    generate_random_weather(&current_weather);
    generate_random_weather(&next_weather);

    int hours_diff = rand() % 48 + 24;
    printf("Weather simulation for the next %d hours:\n", hours_diff);

    simulate_weather(&current_weather, &next_weather, hours_diff);

    return 0;
}