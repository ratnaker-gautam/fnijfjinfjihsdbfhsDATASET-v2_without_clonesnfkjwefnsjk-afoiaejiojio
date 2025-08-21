//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define NUM_DAYS 30

typedef struct {
    char name[20];
    int temperature;
    int humidity;
    int windSpeed;
    int precipitation;
} City;

void generateWeather(City *city, int day) {
    int temperatureChange = rand() % 10 - 5;
    city->temperature += temperatureChange;

    int humidityChange = rand() % 5;
    city->humidity += humidityChange;

    int windSpeedChange = rand() % 10;
    city->windSpeed += windSpeedChange;

    int precipitationChange = rand() % 5;
    city->precipitation += precipitationChange;
}

void printWeather(City *city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %d\n", city->temperature);
    printf("Humidity: %d\n", city->humidity);
    printf("Wind Speed: %d\n", city->windSpeed);
    printf("Precipitation: %d\n\n", city->precipitation);
}

int main() {
    srand(time(NULL));

    City cities[NUM_CITIES];

    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].temperature = rand() % 50 + 10;
        cities[i].humidity = rand() % 50 + 10;
        cities[i].windSpeed = rand() % 50 + 10;
        cities[i].precipitation = rand() % 50 + 10;
    }

    for (int day = 1; day <= NUM_DAYS; day++) {
        for (int i = 0; i < NUM_CITIES; i++) {
            generateWeather(&cities[i], day);
        }
    }

    for (int i = 0; i < NUM_CITIES; i++) {
        printWeather(&cities[i]);
    }

    return 0;
}