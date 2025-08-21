//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Definition of weather conditions
#define RAIN 0
#define CLEAR 1
#define THUNDER 2
#define FOG 3

// Definition of weather variables
int current_weather = RAIN;
int weather_change = 0;
int rain_intensity = 0;

// Function to generate weather conditions
void generate_weather() {
    switch (current_weather) {
        case RAIN:
            if (rain_intensity == 0) {
                current_weather = CLEAR;
                weather_change = 1;
            } else {
                rain_intensity++;
            }
            break;
        case CLEAR:
            if (weather_change == 1) {
                current_weather = THUNDER;
                weather_change = 0;
            }
            break;
        case THUNDER:
            if (weather_change == 0) {
                current_weather = RAIN;
                weather_change = 1;
            }
            break;
        case FOG:
            current_weather = CLEAR;
            weather_change = 1;
            break;
    }
}

// Main program
int main() {
    srand(time(NULL));
    while (1) {
        generate_weather();
        printf("Current weather: %s\n", current_weather == RAIN ? "Rain" : "Clear");
        printf("Rain intensity: %d\n", rain_intensity);
        sleep(1);
    }
    return 0;
}