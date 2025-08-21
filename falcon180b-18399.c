//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define NUM_DAYS 30

struct City {
    char name[20];
    int temperature;
    int humidity;
};

void generateCities(struct City* cities) {
    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i+1);
        cities[i].temperature = rand() % 100;
        cities[i].humidity = rand() % 100;
    }
}

void printCity(struct City city) {
    printf("City: %s\n", city.name);
    printf("Temperature: %d\n", city.temperature);
    printf("Humidity: %d\n");
}

void simulateWeather(struct City* cities, int days) {
    for (int i = 0; i < NUM_CITIES; i++) {
        for (int j = 0; j < days; j++) {
            int tempChange = rand() % 10 - 5;
            int humidityChange = rand() % 10 - 5;

            cities[i].temperature += tempChange;
            cities[i].humidity += humidityChange;
        }
    }
}

void printWeatherReport(struct City* cities) {
    for (int i = 0; i < NUM_CITIES; i++) {
        printf("Weather Report for City %s:\n", cities[i].name);
        printf("Day 1: Temperature = %d, Humidity = %d\n", cities[i].temperature, cities[i].humidity);
    }
}

int main() {
    srand(time(NULL));

    struct City cities[NUM_CITIES];
    generateCities(cities);

    simulateWeather(cities, NUM_DAYS);

    printWeatherReport(cities);

    return 0;
}