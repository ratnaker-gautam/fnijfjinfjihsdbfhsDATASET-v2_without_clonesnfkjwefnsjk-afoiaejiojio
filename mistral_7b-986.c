//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CITY_COUNT 5

struct Weather {
    char city[20];
    int temperature;
    int humidity;
};

int main() {
    srand(time(NULL));
    struct Weather cities[CITY_COUNT];

    printf("Current Weather Report\n");
    printf("-----------------------\n");

    for (int i = 0; i < CITY_COUNT; ++i) {
        strcpy(cities[i].city, "City"); // Set city name for demonstration purposes
        cities[i].temperature = rand() % 30 + 5; // Generate random temperature
        cities[i].humidity = rand() % 101; // Generate random humidity

        printf("\n%s:\n", cities[i].city);
        printf("Temperature: %d°C\n", cities[i].temperature);
        printf("Humidity: %d%%\n", cities[i].humidity);
    }

    printf("\nComparing Weather Conditions\n");
    printf("-------------------------------\n");

    for (int i = 0; i < CITY_COUNT - 1; ++i) {
        for (int j = i + 1; j < CITY_COUNT; ++j) {
            if (cities[i].temperature > cities[j].temperature) {
                struct Weather tempCity = cities[i];
                cities[i] = cities[j];
                cities[j] = tempCity;
            }
        }
    }

    printf("\nSorted Weather Report:\n");
    printf("--------------------------\n");

    for (int i = 0; i < CITY_COUNT; ++i) {
        printf("\n%s:\n", cities[i].city);
        printf("Temperature: %d°C\n", cities[i].temperature);
        printf("Humidity: %d%%\n", cities[i].humidity);
    }

    return 0;
}