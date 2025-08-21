//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 4
#define DAY_LENGTH 24

struct weather_data {
    int temperature;
    int humidity;
    char weather_type[10];
};

struct weather_data get_weather(int day) {
    struct weather_data wd;
    switch (day % WEATHER_TYPES) {
        case 0:
            wd.temperature = 25;
            wd.humidity = 60;
            strcpy(wd.weather_type, "Sunny");
            break;
        case 1:
            wd.temperature = 20;
            wd.humidity = 80;
            strcpy(wd.weather_type, "Rainy");
            break;
        case 2:
            wd.temperature = 28;
            wd.humidity = 65;
            strcpy(wd.weather_type, "Cloudy");
            break;
        case 3:
            wd.temperature = 30;
            wd.humidity = 70;
            strcpy(wd.weather_type, "Windy");
            break;
        default:
            wd.temperature = 25;
            wd.humidity = 60;
            strcpy(wd.weather_type, "Sunny");
            break;
    }
    return wd;
}

int main() {
    int day = 0;
    struct weather_data wd;
    while (1) {
        wd = get_weather(day);
        printf("It's %s outside, with a temperature of %d°C and humidity of %d%.\n",
            wd.weather_type, wd.temperature, wd.humidity);
        if (wd.temperature < 0) {
            break;
        }
        day++;
        if (day >= DAY_LENGTH) {
            day = 0;
        }
    }
    return 0;
}