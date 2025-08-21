//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define NUM_DAYS 7

struct City {
    char name[20];
    int temperature;
    int humidity;
    int windSpeed;
};

void initCities(struct City cities[NUM_CITIES]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].temperature = rand() % 41 + 5; // Temperature range: 5°C to 45°C
        cities[i].humidity = rand() % 101; // Humidity range: 0% to 100%
        cities[i].windSpeed = rand() % 21 + 1; // Wind speed range: 1 m/s to 21 m/s
    }
}

void printCity(struct City city) {
    printf("City: %s\n", city.name);
    printf("Temperature: %d°C\n", city.temperature);
    printf("Humidity: %d%%\n", city.humidity);
    printf("Wind Speed: %d m/s\n\n", city.windSpeed);
}

void printCities(struct City cities[NUM_CITIES]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        printCity(cities[i]);
    }
}

void simulateWeather(struct City cities[NUM_CITIES], int numDays) {
    srand(time(NULL));
    for (int i = 0; i < numDays; i++) {
        for (int j = 0; j < NUM_CITIES; j++) {
            cities[j].temperature += rand() % 3 - 1; // Temperature change range: -2°C to 1°C
            cities[j].humidity += rand() % 6 - 3; // Humidity change range: -3% to 3%
            cities[j].windSpeed += rand() % 6 - 3; // Wind speed change range: -3 m/s to 3 m/s
        }
        printf("Day %d\n", i + 1);
        printCities(cities);
    }
}

int main() {
    struct City cities[NUM_CITIES];
    initCities(cities);
    simulateWeather(cities, NUM_DAYS);
    return 0;
}