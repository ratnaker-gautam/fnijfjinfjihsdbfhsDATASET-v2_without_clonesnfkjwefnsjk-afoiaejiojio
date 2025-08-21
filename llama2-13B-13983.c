//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define DAY_LENGTH 24

typedef struct weather {
    char type[20];
    int temperature;
    int humidity;
} weather_t;

weather_t weather[5];
int current_weather = 0;

void init_weather() {
    weather[0].type[0] = 'S'; // Sunny
    weather[0].temperature = 25;
    weather[0].humidity = 40;

    weather[1].type[0] = 'C'; // Cloudy
    weather[1].temperature = 18;
    weather[1].humidity = 60;

    weather[2].type[0] = 'R'; // Rainy
    weather[2].temperature = 12;
    weather[2].humidity = 80;

    weather[3].type[0] = 'S'; // Sunny
    weather[3].temperature = 28;
    weather[3].humidity = 45;

    weather[4].type[0] = 'T'; // Thunderstorm
    weather[4].temperature = 22;
    weather[4].humidity = 70;
}

void print_weather() {
    printf("Current weather: %s\n", weather[current_weather].type);
    printf("Temperature: %d Celsius\n", weather[current_weather].temperature);
    printf("Humidity: %d%%\n", weather[current_weather].humidity);
}

void next_weather() {
    current_weather = (current_weather + 1) % WEATHER_TYPES;
}

int main() {
    srand(time(NULL));
    init_weather();

    while (1) {
        print_weather();
        next_weather();

        // Add some randomness to the weather simulation
        int random_weather = rand() % WEATHER_TYPES;
        weather[current_weather].type[0] = weather[random_weather].type[0];
        weather[current_weather].temperature = weather[random_weather].temperature;
        weather[current_weather].humidity = weather[random_weather].humidity;

        if (weather[current_weather].type[0] == 'T') {
            // Thunderstorms can last for a few hours, so we'll simulate that
            sleep(rand() % 3 * 3600);
        }
    }

    return 0;
}