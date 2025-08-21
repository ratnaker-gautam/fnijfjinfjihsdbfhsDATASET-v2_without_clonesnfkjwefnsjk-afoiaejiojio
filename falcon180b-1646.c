//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_WEATHER_TYPES 10
#define DAY_IN_SECONDS 86400

// Weather types
enum {
    SUNNY,
    CLOUDY,
    RAINY,
    THUNDERSTORM,
    SNOWY,
    FOGGY,
    WINDY,
    HUMID,
    DRY,
    HOT,
    COLD
};

struct City {
    char name[50];
    int weatherType;
};

struct City cities[MAX_CITIES];

void initCities() {
    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].weatherType = SUNNY;
        sprintf(cities[i].name, "City %d", i + 1);
    }
}

void displayCities() {
    for (int i = 0; i < MAX_CITIES; i++) {
        printf("City %s: ", cities[i].name);
        switch (cities[i].weatherType) {
            case SUNNY:
                printf("Sunny\n");
                break;
            case CLOUDY:
                printf("Cloudy\n");
                break;
            case RAINY:
                printf("Rainy\n");
                break;
            case THUNDERSTORM:
                printf("Thunderstorm\n");
                break;
            case SNOWY:
                printf("Snowy\n");
                break;
            case FOGGY:
                printf("Foggy\n");
                break;
            case WINDY:
                printf("Windy\n");
                break;
            case HUMID:
                printf("Humid\n");
                break;
            case DRY:
                printf("Dry\n");
                break;
            case HOT:
                printf("Hot\n");
                break;
            case COLD:
                printf("Cold\n");
                break;
            default:
                printf("Unknown\n");
                break;
        }
    }
}

void updateWeather() {
    for (int i = 0; i < MAX_CITIES; i++) {
        int randomWeather = rand() % MAX_WEATHER_TYPES;
        cities[i].weatherType = randomWeather;
    }
}

int main() {
    srand(time(NULL));
    initCities();
    while (1) {
        displayCities();
        updateWeather();
        sleep(DAY_IN_SECONDS);
    }
    return 0;
}