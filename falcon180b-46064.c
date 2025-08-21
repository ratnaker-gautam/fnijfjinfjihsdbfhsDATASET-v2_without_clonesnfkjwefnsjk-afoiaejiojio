//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WEATHER_TYPES 10
#define MAX_CITIES 10

typedef struct {
    char name[50];
    int temperature;
    int humidity;
    int windSpeed;
    int weatherType;
} Weather;

int main() {
    srand(time(NULL));
    int numCities = rand() % MAX_CITIES + 1;
    Weather cities[MAX_CITIES];

    for (int i = 0; i < numCities; i++) {
        cities[i].temperature = rand() % 50 + 10;
        cities[i].humidity = rand() % 100;
        cities[i].windSpeed = rand() % 30 + 5;
        cities[i].weatherType = rand() % MAX_WEATHER_TYPES;
    }

    for (int i = 0; i < numCities; i++) {
        printf("City %d:\n", i + 1);
        printf("Name: %s\n", cities[i].name);
        printf("Temperature: %d°C\n", cities[i].temperature);
        printf("Humidity: %d%%\n", cities[i].humidity);
        printf("Wind Speed: %d m/s\n", cities[i].windSpeed);
        printf("Weather Type: ");
        switch (cities[i].weatherType) {
            case 0:
                printf("Sunny\n");
                break;
            case 1:
                printf("Cloudy\n");
                break;
            case 2:
                printf("Rainy\n");
                break;
            case 3:
                printf("Snowy\n");
                break;
            case 4:
                printf("Stormy\n");
                break;
            default:
                printf("Unknown\n");
        }
        printf("\n");
    }

    return 0;
}