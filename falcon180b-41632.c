//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: statistical
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CITIES 100
#define MAX_DAYS 365
#define MIN_TEMP -50
#define MAX_TEMP 50

typedef struct {
    char name[20];
    int x;
    int y;
} City;

typedef struct {
    int day;
    int temp[MAX_CITIES];
} WeatherData;

void initCities(City cities[MAX_CITIES]) {
    for (int i = 0; i < MAX_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
    }
}

void generateWeather(WeatherData weather[MAX_DAYS], City cities[MAX_CITIES]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_DAYS; i++) {
        for (int j = 0; j < MAX_CITIES; j++) {
            weather[i].temp[j] = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        }
    }
}

void printWeather(WeatherData weather[MAX_DAYS], City cities[MAX_CITIES]) {
    for (int i = 0; i < MAX_DAYS; i++) {
        printf("Day %d:\n", i + 1);
        for (int j = 0; j < MAX_CITIES; j++) {
            printf("City %s: %d degrees\n", weather[i].temp[j] < 0? "Antarctica" : "Equator", abs(weather[i].temp[j]));
        }
    }
}

int main() {
    City cities[MAX_CITIES];
    initCities(cities);

    WeatherData weather[MAX_DAYS];
    generateWeather(weather, cities);

    printWeather(weather, cities);

    return 0;
}