//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAY_LENGTH 86400  // 24 hours in seconds
#define WEATHER_TYPES 5  // 5 possible weather conditions
#define WEATHER_DESCRIPTIONS ["Sunny", "Rainy", "Cloudy", "Snowy", "Stormy"]

typedef struct weather {
    int temperature;  // current temperature in degrees Celsius
    char description[20]; // current weather condition
} weather_t;

weather_t get_weather() {
    // simulate weather conditions based on current time and randomness
    int hour = time(NULL) / 3600;  // current hour in hours
    int weather_index = (hour / 6) % WEATHER_TYPES;  // calculate weather index based on hour
    weather_t weather;

    if (weather_index == 0) {  // Sunny
        weather.temperature = 25;
        strcpy(weather.description, "Sunny");
    } else if (weather_index == 1) {  // Rainy
        weather.temperature = 15;
        strcpy(weather.description, "Rainy");
    } else if (weather_index == 2) {  // Cloudy
        weather.temperature = 18;
        strcpy(weather.description, "Cloudy");
    } else if (weather_index == 3) {  // Snowy
        weather.temperature = -5;
        strcpy(weather.description, "Snowy");
    } else if (weather_index == 4) {  // Stormy
        weather.temperature = 10;
        strcpy(weather.description, "Stormy");
    }

    return weather;
}

int main() {
    weather_t weather;
    int i = 0;

    while (1) {
        weather = get_weather();
        printf("Current weather: %s, temperature is %d\n", weather.description, weather.temperature);
        sleep(1);  // simulate one second passing
        i++;

        if (i >= DAY_LENGTH) {
            break;
        }
    }

    return 0;
}