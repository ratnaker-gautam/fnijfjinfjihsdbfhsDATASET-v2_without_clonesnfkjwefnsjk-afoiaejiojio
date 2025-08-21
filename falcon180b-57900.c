//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define SECONDS_IN_MINUTE 60

enum {
    SUNNY = 1,
    CLOUDY = 2,
    RAINY = 3,
    SNOWY = 4
};

struct weather_data {
    int temperature;
    int humidity;
    int wind_speed;
    int precipitation;
    int weather_type;
};

void generate_random_weather(struct weather_data *weather) {
    weather->temperature = rand() % 100;
    weather->humidity = rand() % 100;
    weather->wind_speed = rand() % 50;
    weather->precipitation = rand() % 100;

    switch (rand() % 5) {
        case 0:
            weather->weather_type = SUNNY;
            break;
        case 1:
            weather->weather_type = CLOUDY;
            break;
        case 2:
            weather->weather_type = RAINY;
            break;
        case 3:
            weather->weather_type = SNOWY;
            break;
        default:
            weather->weather_type = SUNNY;
            break;
    }
}

void print_weather_data(struct weather_data *weather) {
    printf("Temperature: %d°C\n", weather->temperature);
    printf("Humidity: %d%%\n", weather->humidity);
    printf("Wind Speed: %d m/s\n", weather->wind_speed);
    printf("Precipitation: %d mm\n", weather->precipitation);
    printf("Weather Type: ");

    switch (weather->weather_type) {
        case SUNNY:
            printf("Sunny\n");
            break;
        case CLOUDY:
            printf("Cloudy\n");
            break;
        case RAINY:
            printf("Rainy\n");
            break;
        case SNOWY:
            printf("Snowy\n");
            break;
        default:
            printf("Unknown\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    struct weather_data weather;

    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        for (int j = 0; j < HOURS_IN_DAY; j++) {
            generate_random_weather(&weather);
            print_weather_data(&weather);
            printf("\n");
        }
        printf("\n");
    }

    return 0;
}