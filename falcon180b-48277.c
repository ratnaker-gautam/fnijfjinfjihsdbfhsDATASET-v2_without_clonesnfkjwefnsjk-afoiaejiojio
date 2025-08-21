//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5 // number of weather types
#define DAYS_IN_A_WEEK 7
#define HOURS_IN_A_DAY 24

enum weather_type {
    SUNNY = 0,
    CLOUDY = 1,
    RAINY = 2,
    SNOWY = 3,
    STORMY = 4
};

struct weather_data {
    enum weather_type type;
    int temperature; // in Celsius
    int humidity; // in percentage
};

void generate_random_weather(struct weather_data* weather) {
    int random_number = rand() % WEATHER_TYPES;
    weather->type = (enum weather_type)random_number;
    weather->temperature = rand() % 41 - 20; // between -20 and 20 degrees Celsius
    weather->humidity = rand() % 101; // between 0 and 100
}

void print_weather(struct weather_data weather) {
    switch (weather.type) {
        case SUNNY:
            printf("The weather is sunny with a temperature of %d degrees Celsius and a humidity of %d%%\n", weather.temperature, weather.humidity);
            break;
        case CLOUDY:
            printf("The weather is cloudy with a temperature of %d degrees Celsius and a humidity of %d%%\n", weather.temperature, weather.humidity);
            break;
        case RAINY:
            printf("The weather is rainy with a temperature of %d degrees Celsius and a humidity of %d%%\n", weather.temperature, weather.humidity);
            break;
        case SNOWY:
            printf("The weather is snowy with a temperature of %d degrees Celsius and a humidity of %d%%\n", weather.temperature, weather.humidity);
            break;
        case STORMY:
            printf("The weather is stormy with a temperature of %d degrees Celsius and a humidity of %d%%\n", weather.temperature, weather.humidity);
            break;
    }
}

int main() {
    srand(time(NULL));

    struct weather_data weather[DAYS_IN_A_WEEK];
    for (int i = 0; i < DAYS_IN_A_WEEK; i++) {
        generate_random_weather(&weather[i]);
        printf("Day %d: ", i + 1);
        print_weather(weather[i]);
    }

    return 0;
}