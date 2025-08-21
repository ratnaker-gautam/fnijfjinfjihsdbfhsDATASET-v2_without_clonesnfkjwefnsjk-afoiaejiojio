//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 30
#define MIN_TEMP -20
#define WIND_SPEED 5

typedef struct {
    int temperature;
    int windSpeed;
} weather_data_t;

weather_data_t current_weather;

void init_weather() {
    current_weather.temperature = (rand() % 100) + MIN_TEMP;
    current_weather.windSpeed = (rand() % 100) + WIND_SPEED;
}

void update_weather() {
    if (current_weather.temperature > MAX_TEMP) {
        current_weather.temperature -= 5;
    } else if (current_weather.temperature < MIN_TEMP) {
        current_weather.temperature += 5;
    }

    current_weather.windSpeed += WIND_SPEED;

    if (current_weather.windSpeed > 50) {
        current_weather.windSpeed = 50;
    }
}

void print_weather() {
    printf("Current weather: \n");
    printf("Temperature: %d\n", current_weather.temperature);
    printf("Wind Speed: %d\n", current_weather.windSpeed);
}

int main() {
    init_weather();

    for (int i = 0; i < 10; i++) {
        update_weather();
        print_weather();
    }

    return 0;
}