//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WEATHER_MAX_TEMP 30
#define WEATHER_MIN_TEMP 0
#define WEATHER_DELAY 1000

typedef struct {
    int temperature;
    char weather_state[10];
} weather_t;

weather_t current_weather;

void init_weather() {
    current_weather.temperature = (rand() % 20) + WEATHER_MIN_TEMP;
    current_weather.weather_state[0] = 'S';  // Sunny
}

void update_weather() {
    int new_temperature = (rand() % 20) + WEATHER_MIN_TEMP;
    if (new_temperature > current_weather.temperature) {
        current_weather.temperature = new_temperature;
        strcpy(current_weather.weather_state, "Sunny");
    } else if (new_temperature < current_weather.temperature) {
        current_weather.temperature = new_temperature;
        strcpy(current_weather.weather_state, "Rainy");
    } else {
        current_weather.temperature = new_temperature;
        strcpy(current_weather.weather_state, "Cloudy");
    }
}

void print_weather() {
    printf("Current Weather: %s %d\n", current_weather.weather_state, current_weather.temperature);
}

int main() {
    srand(time(NULL));
    init_weather();

    while (1) {
        update_weather();
        print_weather();
        sleep(WEATHER_DELAY);
    }

    return 0;
}