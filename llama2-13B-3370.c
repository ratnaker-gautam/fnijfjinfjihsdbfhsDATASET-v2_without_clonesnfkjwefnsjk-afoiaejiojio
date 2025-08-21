//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define DAYS_IN_MONTH 31

typedef struct weather_data {
    int temperature;
    int humidity;
    char weather_type[20];
} weather_data;

weather_data generate_weather_data(void) {
    int i = rand() % WEATHER_TYPES;
    weather_data wd;

    switch (i) {
        case 0:
            wd.temperature = rand() % 30 - 15;
            strcpy(wd.weather_type, "Sunny");
            break;
        case 1:
            wd.temperature = rand() % 25 - 10;
            strcpy(wd.weather_type, "Cloudy");
            break;
        case 2:
            wd.temperature = rand() % 20 - 5;
            strcpy(wd.weather_type, "Rainy");
            break;
        case 3:
            wd.temperature = rand() % 25 - 10;
            strcpy(wd.weather_type, "Windy");
            break;
        case 4:
            wd.temperature = rand() % 30 - 15;
            strcpy(wd.weather_type, "Stormy");
            break;
        default:
            wd.temperature = 0;
            strcpy(wd.weather_type, "Unknown");
            break;
    }

    return wd;
}

int main(void) {
    srand(time(NULL));

    for (int i = 0; i < DAYS_IN_MONTH; i++) {
        weather_data wd = generate_weather_data();
        printf("Day %d: %s, temperature: %d\n", i + 1, wd.weather_type, wd.temperature);
    }

    return 0;
}