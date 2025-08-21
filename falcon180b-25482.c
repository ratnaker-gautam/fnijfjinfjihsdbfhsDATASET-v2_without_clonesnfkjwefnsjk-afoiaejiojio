//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DAYS 365

typedef struct {
    char name[30];
    int temperature;
    int humidity;
    int windSpeed;
    int precipitation;
} City;

City cities[MAX_CITIES];
int numCities;

void generateRandomCity() {
    cities[numCities].temperature = rand() % 101;
    cities[numCities].humidity = rand() % 101;
    cities[numCities].windSpeed = rand() % 101;
    cities[numCities].precipitation = rand() % 101;
    strcpy(cities[numCities].name, "City ");
    int i;
    for (i = strlen(cities[numCities].name); i < 29; i++) {
        cities[numCities].name[i] = rand() % 26 + 'a';
    }
    cities[numCities].name[i] = '\0';
    numCities++;
}

void generateRandomWeather(City *city) {
    city->temperature = rand() % 101;
    city->humidity = rand() % 101;
    city->windSpeed = rand() % 101;
    city->precipitation = rand() % 101;
}

void printCityWeather(City *city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %d\n", city->temperature);
    printf("Humidity: %d\n", city->humidity);
    printf("Wind Speed: %d\n", city->windSpeed);
    printf("Precipitation: %d\n\n", city->precipitation);
}

void printWeatherForAllCities() {
    int i;
    for (i = 0; i < numCities; i++) {
        printCityWeather(&cities[i]);
    }
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_CITIES; i++) {
        generateRandomCity();
    }
    printf("Initial weather for %d cities:\n", numCities);
    printWeatherForAllCities();
    int day = 0;
    while (day < MAX_DAYS) {
        printf("Day %d:\n", day + 1);
        for (i = 0; i < numCities; i++) {
            generateRandomWeather(&cities[i]);
            printCityWeather(&cities[i]);
        }
        day++;
    }
    return 0;
}