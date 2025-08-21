//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CITY_COUNT 5
#define WEATHER_COUNT 4
#define MIN_TEMP -20
#define MAX_TEMP 45
#define MIN_PRES 950
#define MAX_PRES 1050
#define MIN_RH 30
#define MAX_RH 90
#define MIN_WIND 0
#define MAX_WIND 30

typedef struct City {
    char name[20];
    float temp;
    float pressure;
    float humidity;
    float wind_speed;
} City;

void initializeCities(City cities[]) {
    for (int i = 0; i < CITY_COUNT; i++) {
        cities[i].temp = MIN_TEMP + (rand() % (MAX_TEMP - MIN_TEMP + 1));
        cities[i].pressure = MIN_PRES + (rand() % (MAX_PRES - MIN_PRES + 1));
        cities[i].humidity = MIN_RH + (rand() % (MAX_RH - MIN_RH + 1));
        cities[i].wind_speed = MIN_WIND + (rand() % (MAX_WIND - MIN_WIND + 1));
        sprintf(cities[i].name, "City %d", i + 1);
    }
}

void printWeather(City city) {
    printf("\n---------------WEATHER REPORT-----------------\n");
    printf("City Name : %s\n", city.name);
    printf("Temperature : %.2f degrees Celsius\n", city.temp);
    printf("Atmospheric Pressure : %.2f hPa\n", city.pressure);
    printf("Relative Humidity : %.2f %%\n", city.humidity);
    printf("Wind Speed : %.2f km/h\n", city.wind_speed);
}

void simulateWeather(City cities[]) {
    srand(time(NULL));
    for (int i = 0; i < CITY_COUNT; i++) {
        cities[i].temp += (rand() % 5 - 2);
        cities[i].pressure += (rand() % 10 - 5);
        cities[i].humidity += (rand() % 10 - 5);
        cities[i].wind_speed += (rand() % 5 + 2);
    }
}

int main() {
    City cities[CITY_COUNT];
    initializeCities(cities);
    for (int i = 0; i < 5; i++) {
        printWeather(cities[i]);
        simulateWeather(cities);
        printWeather(cities[i]);
        printf("\n");
    }
    return 0;
}