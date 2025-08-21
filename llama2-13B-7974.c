//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WEATHER_MAX_TEMP 40
#define WEATHER_MIN_TEMP -20
#define WEATHER_STORM_CHANCE 0.2
#define WEATHER_RAIN_CHANCE 0.5
#define WEATHER_SNOW_CHANCE 0.1
#define WEATHER_WIND_SPEED 5

typedef struct weather {
    int temperature;
    char condition[20];
} weather_t;

weather_t generate_weather(void) {
    weather_t w;
    w.temperature = (rand() % 100) + WEATHER_MIN_TEMP;
    w.condition[0] = 'S'; // Sunny
    if (w.temperature > WEATHER_MAX_TEMP) {
        w.condition[0] = 'H'; // Hot
    } else if (w.temperature < WEATHER_MIN_TEMP) {
        w.condition[0] = 'C'; // Cloudy
    } else if (rand() % 100 < WEATHER_STORM_CHANCE) {
        w.condition[0] = 'R'; // Rainy
    } else if (rand() % 100 < WEATHER_SNOW_CHANCE) {
        w.condition[0] = 'S'; // Snowy
    }
    return w;
}

void print_weather(weather_t w) {
    printf("Weather: %c%c%c\n", w.condition[0], w.condition[1], w.condition[2]);
    if (w.condition[0] == 'H') {
        printf("Temperature: %d°C\n", w.temperature);
    } else if (w.condition[0] == 'C') {
        printf("Temperature: %d°F\n", (w.temperature * 9/5) + 32);
    } else if (w.condition[0] == 'R') {
        printf("Rain Chance: %d%%\n", (w.temperature - WEATHER_MIN_TEMP) * 10);
    } else if (w.condition[0] == 'S') {
        printf("Snow Chance: %d%%\n", (w.temperature - WEATHER_MIN_TEMP) * 10);
    }
}

int main() {
    weather_t w;
    int i;
    for (i = 0; i < 10; i++) {
        w = generate_weather();
        print_weather(w);
        sleep(1); // Simulate time passing
    }
    return 0;
}