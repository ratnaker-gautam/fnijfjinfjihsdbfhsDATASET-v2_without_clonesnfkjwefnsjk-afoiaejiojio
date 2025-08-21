//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10

typedef struct {
    char name[20];
    float temperature;
    float humidity;
    float pressure;
    float windSpeed;
    float windDirection;
    float precipitation;
    int weatherCondition;
} City;

void generateRandomWeather(City *city) {
    city->temperature = rand() % 50 + 1;
    city->humidity = rand() % 101;
    city->pressure = rand() % 101;
    city->windSpeed = rand() % 51 + 1;
    city->windDirection = rand() % 361;
    city->precipitation = rand() % 101;
    city->weatherCondition = rand() % 7;
}

void printCityWeather(City *city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %.2f °C\n", city->temperature);
    printf("Humidity: %.2f %%\n", city->humidity);
    printf("Pressure: %.2f hPa\n", city->pressure);
    printf("Wind Speed: %.2f m/s\n", city->windSpeed);
    printf("Wind Direction: %.2f °\n", city->windDirection);
    printf("Precipitation: %.2f mm\n", city->precipitation);
    printf("Weather Condition: ");
    switch (city->weatherCondition) {
        case 0:
            printf("Sunny\n");
            break;
        case 1:
            printf("Partly Cloudy\n");
            break;
        case 2:
            printf("Cloudy\n");
            break;
        case 3:
            printf("Rainy\n");
            break;
        case 4:
            printf("Thunderstorm\n");
            break;
        case 5:
            printf("Snowy\n");
            break;
        case 6:
            printf("Hazy\n");
            break;
        default:
            printf("Unknown\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    City cities[MAX_CITIES];

    // Initialize city names
    for (int i = 0; i < MAX_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
    }

    // Generate random weather for each city
    for (int i = 0; i < MAX_CITIES; i++) {
        generateRandomWeather(&cities[i]);
    }

    // Print weather for each city
    for (int i = 0; i < MAX_CITIES; i++) {
        printCityWeather(&cities[i]);
    }

    return 0;
}