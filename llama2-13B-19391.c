//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WEATHER_MAX_TEMP 40
#define WEATHER_MIN_TEMP 0
#define WEATHER_MAX_HUMID 90
#define WEATHER_MIN_HUMID 20
#define WEATHER_MAX_WIND 100
#define WEATHER_MIN_WIND 20

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
} weather_data_t;

weather_data_t current_weather;
weather_data_t previous_weather;

void update_weather(void);
void print_weather(void);

int main(void) {
    srand(time(NULL));

    current_weather.temperature = (rand() % (WEATHER_MAX_TEMP - WEATHER_MIN_TEMP)) + WEATHER_MIN_TEMP;
    current_weather.humidity = (rand() % (WEATHER_MAX_HUMID - WEATHER_MIN_HUMID)) + WEATHER_MIN_HUMID;
    current_weather.windSpeed = (rand() % (WEATHER_MAX_WIND - WEATHER_MIN_WIND)) + WEATHER_MIN_WIND;

    previous_weather = current_weather;

    while (1) {
        update_weather();
        print_weather();
        sleep(1);
    }

    return 0;
}

void update_weather(void) {
    current_weather.temperature += (rand() % 10) - 5;
    current_weather.humidity += (rand() % 10) - 5;
    current_weather.windSpeed += (rand() % 10) - 5;

    if (current_weather.temperature < WEATHER_MIN_TEMP) {
        current_weather.temperature = WEATHER_MIN_TEMP;
    } else if (current_weather.temperature > WEATHER_MAX_TEMP) {
        current_weather.temperature = WEATHER_MAX_TEMP;
    }

    if (current_weather.humidity < WEATHER_MIN_HUMID) {
        current_weather.humidity = WEATHER_MIN_HUMID;
    } else if (current_weather.humidity > WEATHER_MAX_HUMID) {
        current_weather.humidity = WEATHER_MAX_HUMID;
    }

    if (current_weather.windSpeed < WEATHER_MIN_WIND) {
        current_weather.windSpeed = WEATHER_MIN_WIND;
    } else if (current_weather.windSpeed > WEATHER_MAX_WIND) {
        current_weather.windSpeed = WEATHER_MAX_WIND;
    }
}

void print_weather(void) {
    printf("Current Weather:\n");
    printf("Temperature: %d\n", current_weather.temperature);
    printf("Humidity: %d\n", current_weather.humidity);
    printf("Wind Speed: %d\n", current_weather.windSpeed);

    printf("Previous Weather:\n");
    printf("Temperature: %d\n", previous_weather.temperature);
    printf("Humidity: %d\n", previous_weather.humidity);
    printf("Wind Speed: %d\n", previous_weather.windSpeed);
}