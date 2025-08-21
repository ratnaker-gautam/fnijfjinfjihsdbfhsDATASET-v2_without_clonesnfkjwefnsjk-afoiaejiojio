//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMP 30
#define MIN_TEMP -10
#define WIND_SPEED 2
#define HUMIDITY 60

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
} weather_data_t;

weather_data_t current_weather;

void init_weather() {
    current_weather.temperature = (int)(rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP);
    current_weather.humidity = (int)(rand() % (HUMIDITY - 10 + 1) + 10);
    current_weather.windSpeed = (int)(rand() % (WIND_SPEED - 1) + 1);
}

void print_weather() {
    printf("Current Weather: \n");
    printf("Temperature: %d\n", current_weather.temperature);
    printf("Humidity: %d\n", current_weather.humidity);
    printf("Wind Speed: %d\n", current_weather.windSpeed);
}

void update_weather() {
    int temp_change = (int)(rand() % 10 - 5);
    int hum_change = (int)(rand() % 10 - 5);
    int wind_change = (int)(rand() % 10 - 5);

    current_weather.temperature += temp_change;
    current_weather.humidity += hum_change;
    current_weather.windSpeed += wind_change;

    if (current_weather.temperature < MIN_TEMP) {
        current_weather.temperature = MIN_TEMP;
    } else if (current_weather.temperature > MAX_TEMP) {
        current_weather.temperature = MAX_TEMP;
    }

    if (current_weather.humidity < 10) {
        current_weather.humidity = 10;
    } else if (current_weather.humidity > HUMIDITY) {
        current_weather.humidity = HUMIDITY;
    }

    if (current_weather.windSpeed < 1) {
        current_weather.windSpeed = 1;
    } else if (current_weather.windSpeed > WIND_SPEED) {
        current_weather.windSpeed = WIND_SPEED;
    }
}

int main() {
    init_weather();

    while (1) {
        print_weather();
        update_weather();
        sleep(1);
    }

    return 0;
}