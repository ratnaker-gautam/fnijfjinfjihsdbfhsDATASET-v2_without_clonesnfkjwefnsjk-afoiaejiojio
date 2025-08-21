//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the number of days in a week
#define DAYS_IN_WEEK 7

// Define the number of hours in a day
#define HOURS_IN_DAY 24

struct Weather {
    int condition;
    int temperature;
};

// Function to generate random weather conditions
struct Weather generateWeather() {
    struct Weather weather;
    int condition = rand() % 4;
    switch(condition) {
        case 0:
            weather.condition = SUNNY;
            break;
        case 1:
            weather.condition = CLOUDY;
            break;
        case 2:
            weather.condition = RAINY;
            break;
        case 3:
            weather.condition = SNOWY;
            break;
    }
    weather.temperature = rand() % 41 + 1;
    return weather;
}

// Function to print weather conditions
void printWeather(struct Weather weather) {
    switch(weather.condition) {
        case SUNNY:
            printf("It's a sunny day!\n");
            break;
        case CLOUDY:
            printf("The sky is cloudy.\n");
            break;
        case RAINY:
            printf("It's raining outside.\n");
            break;
        case SNOWY:
            printf("It's snowing!\n");
            break;
    }
    printf("The temperature is %d degrees.\n", weather.temperature);
}

int main() {
    srand(time(NULL));

    // Initialize weather conditions for each day of the week
    struct Weather weather[DAYS_IN_WEEK];
    for(int i=0; i<DAYS_IN_WEEK; i++) {
        weather[i] = generateWeather();
    }

    // Print weather conditions for each day of the week
    for(int i=0; i<DAYS_IN_WEEK; i++) {
        printf("Day %d:\n", i+1);
        printWeather(weather[i]);
    }

    return 0;
}