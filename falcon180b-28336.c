//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60

// Weather conditions
#define CLEAR 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

struct Weather {
    int condition;
    int temperature;
};

void generate_weather(struct Weather *weather, int seed) {
    srand(seed);
    weather->condition = rand() % 4;
    weather->temperature = rand() % 30 - 10;
}

void print_weather(struct Weather weather) {
    switch(weather.condition) {
        case CLEAR:
            printf("It's a clear day with a temperature of %d degrees.\n", weather.temperature);
            break;
        case CLOUDY:
            printf("The sky is cloudy with a temperature of %d degrees.\n", weather.temperature);
            break;
        case RAINY:
            printf("It's raining with a temperature of %d degrees.\n", weather.temperature);
            break;
        case SNOWY:
            printf("It's snowing with a temperature of %d degrees.\n", weather.temperature);
            break;
    }
}

int main() {
    struct Weather weather;
    int seed = time(NULL);
    generate_weather(&weather, seed);
    printf("The weather today is: ");
    print_weather(weather);
    return 0;
}