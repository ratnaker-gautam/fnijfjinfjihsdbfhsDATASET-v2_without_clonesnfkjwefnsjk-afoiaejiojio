//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants for weather elements
#define MIN_TEMP 0
#define MAX_TEMP 40
#define MIN_HUM 0
#define MAX_HUM 100
#define MIN_WIND 0
#define MAX_WIND 100
#define MIN_PRESS 1013
#define MAX_PRESS 1043

// Define weather data structure
typedef struct {
    int temp;
    int hum;
    int wind;
    int press;
} weather_t;

// Define function to generate random weather data
void generate_weather(weather_t *data) {
    // Generate random temperature
    data->temp = rand() % (MAX_TEMP - MIN_TEMP) + MIN_TEMP;

    // Generate random humidity
    data->hum = rand() % (MAX_HUM - MIN_HUM) + MIN_HUM;

    // Generate random wind speed
    data->wind = rand() % (MAX_WIND - MIN_WIND) + MIN_WIND;

    // Generate random pressure
    data->press = rand() % (MAX_PRESS - MIN_PRESS) + MIN_PRESS;
}

// Define function to print weather data
void print_weather(weather_t data) {
    printf("Weather: \n");
    printf("  Temperature: %d\n", data.temp);
    printf("  Humidity: %d\n", data.hum);
    printf("  Wind Speed: %d\n", data.wind);
    printf("  Pressure: %d\n", data.press);
}

int main() {
    weather_t data;

    // Generate weather data 10 times
    for (int i = 0; i < 10; i++) {
        generate_weather(&data);
        print_weather(data);
    }

    return 0;
}