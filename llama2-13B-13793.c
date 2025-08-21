//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define DAY_LENGTH 24

typedef struct {
    char type[20];
    int temperature;
    int humidity;
} weather_t;

weather_t weather[WEATHER_TYPES];
int current_weather = 0;

void init_weather() {
    weather[0].type[0] = 'S'; // Sunny
    weather[0].temperature = 25;
    weather[0].humidity = 50;

    weather[1].type[0] = 'C'; // Cloudy
    weather[1].temperature = 18;
    weather[1].humidity = 80;

    weather[2].type[0] = 'R'; // Rainy
    weather[2].temperature = 12;
    weather[2].humidity = 90;

    weather[3].type[0] = 'S'; // Snowy
    weather[3].temperature = -5;
    weather[3].humidity = 70;

    weather[4].type[0] = 'T'; // Thunderstorm
    weather[4].temperature = 20;
    weather[4].humidity = 60;
}

void update_weather() {
    int hour = (rand() % DAY_LENGTH) % 24;

    if (hour < 6) {
        current_weather = 0; // Sunny
    } else if (hour < 12) {
        current_weather = 1; // Cloudy
    } else if (hour < 18) {
        current_weather = 2; // Rainy
    } else if (hour < 20) {
        current_weather = 3; // Snowy
    } else {
        current_weather = 4; // Thunderstorm
    }
}

void print_weather() {
    printf("Current Weather: %s\n", weather[current_weather].type);
    printf("Temperature: %d\n", weather[current_weather].temperature);
    printf("Humidity: %d\n", weather[current_weather].humidity);
}

int main() {
    init_weather();

    while (1) {
        update_weather();
        print_weather();
        sleep(1); // simulate 1 minute passing
    }

    return 0;
}