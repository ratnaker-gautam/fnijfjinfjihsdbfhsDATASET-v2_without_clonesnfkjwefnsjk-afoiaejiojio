//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define WEATHER_TYPES 5

enum weather_types {
    SUNNY = 0,
    CLOUDY = 1,
    RAINY = 2,
    SNOWY = 3,
    STORMY = 4
};

struct day {
    int temperature;
    enum weather_types weather;
};

int main(int argc, char *argv[]) {
    srand(time(NULL));
    struct day weather_forecast[MAX_DAYS];
    int i;

    for (i = 0; i < MAX_DAYS; i++) {
        weather_forecast[i].temperature = rand() % 41 - 20; // Temperature between -20°C and 40°C
        weather_forecast[i].weather = (enum weather_types) rand() % WEATHER_TYPES; // Random weather type
    }

    printf("Weather forecast for the next %d days:\n", MAX_DAYS);
    for (i = 0; i < MAX_DAYS; i++) {
        switch (weather_forecast[i].weather) {
            case SUNNY:
                printf("%d. %s, %d°C\n", i + 1, "Sunny", weather_forecast[i].temperature);
                break;
            case CLOUDY:
                printf("%d. %s, %d°C\n", i + 1, "Cloudy", weather_forecast[i].temperature);
                break;
            case RAINY:
                printf("%d. %s, %d°C\n", i + 1, "Rainy", weather_forecast[i].temperature);
                break;
            case SNOWY:
                printf("%d. %s, %d°C\n", i + 1, "Snowy", weather_forecast[i].temperature);
                break;
            case STORMY:
                printf("%d. %s, %d°C\n", i + 1, "Stormy", weather_forecast[i].temperature);
                break;
        }
    }

    return 0;
}