//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5

typedef struct {
    char name[20];
    int temperature;
    int humidity;
    int windSpeed;
} City;

void initCities(City cities[NUM_CITIES]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].temperature = rand() % 40 + 10;
        cities[i].humidity = rand() % 90 + 10;
        cities[i].windSpeed = rand() % 20 + 1;
    }
}

void printCity(City city) {
    printf("Name: %s\n", city.name);
    printf("Temperature: %d\n", city.temperature);
    printf("Humidity: %d\n", city.humidity);
    printf("Wind Speed: %d\n\n", city.windSpeed);
}

void simulateWeather(City cities[NUM_CITIES], int duration) {
    srand(time(NULL));

    for (int i = 0; i < duration; i++) {
        for (int j = 0; j < NUM_CITIES; j++) {
            cities[j].temperature += rand() % 5 - 2;
            cities[j].humidity += rand() % 10 - 5;
            cities[j].windSpeed += rand() % 5 - 2;
        }

        printf("Current weather conditions after %d days:\n", i + 1);
        for (int j = 0; j < NUM_CITIES; j++) {
            printCity(cities[j]);
        }
        printf("\n");
    }
}

int main() {
    City cities[NUM_CITIES];
    initCities(cities);

    int duration;
    printf("Enter the duration of the simulation (in days): ");
    scanf("%d", &duration);

    simulateWeather(cities, duration);

    return 0;
}