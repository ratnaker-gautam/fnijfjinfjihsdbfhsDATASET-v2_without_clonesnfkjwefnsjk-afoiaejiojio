//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOCATION_COUNT 5
#define WEATHER_TYPE_COUNT 5

typedef struct {
    char name[30];
    float latitude;
    float longitude;
    int weather[WEATHER_TYPE_COUNT];
} Location;

void set_weather(Location* location, int* weather_types) {
    for (int i = 0; i < WEATHER_TYPE_COUNT; i++) {
        location->weather[i] = weather_types[rand() % WEATHER_TYPE_COUNT];
    }
}

void print_weather(Location location) {
    printf("\nLocation: %s\n", location.name);
    printf("Latitude: %.2f\n", location.latitude);
    printf("Longitude: %.2f\n", location.longitude);

    printf("\nWeather:");
    for (int i = 0; i < WEATHER_TYPE_COUNT; i++) {
        switch (location.weather[i]) {
            case 0:
                printf(" %s", "Sunny");
                break;
            case 1:
                printf(" %s", "Rainy");
                break;
            case 2:
                printf(" %s", "Cloudy");
                break;
            case 3:
                printf(" %s", "Snowy");
                break;
            case 4:
                printf(" %s", "Windy");
                break;
            default:
                printf(" Unknown weather type!");
                break;
        }

        if (i != WEATHER_TYPE_COUNT - 1) {
            printf(", ");
        }
    }

    printf("\n");
}

int main() {
    srand(time(NULL));

    Location locations[LOCATION_COUNT] = {{"New York", 40.71, -74.01}, {"London", 51.5, -0.08}, {"Mumbai", 19.08, 72.88}, {"Sydney", -33.86, 151.20}, {"Rio de Janeiro", -22.9, -43.21}};

    int weather_types[WEATHER_TYPE_COUNT] = {0, 1, 2, 3, 4};

    for (int i = 0; i < LOCATION_COUNT; i++) {
        set_weather(&locations[i], weather_types);
        print_weather(locations[i]);
    }

    return 0;
}