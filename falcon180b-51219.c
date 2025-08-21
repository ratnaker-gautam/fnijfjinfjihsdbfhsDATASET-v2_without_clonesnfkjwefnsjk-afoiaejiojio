//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_CITIES 10
#define NUM_DAYS 30
#define MIN_TEMP 0
#define MAX_TEMP 100

typedef struct {
    char name[20];
    double lat;
    double lon;
    double temp;
} City;

void initCities(City* cities);
void simulateWeather(City* cities, int numDays);
void printCityInfo(const City* city);

int main() {
    City cities[NUM_CITIES];
    initCities(cities);
    simulateWeather(cities, NUM_DAYS);
    return 0;
}

void initCities(City* cities) {
    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].lat = rand() % 90 + 1;
        cities[i].lon = rand() % 180 + 1;
        cities[i].temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    }
}

void simulateWeather(City* cities, int numDays) {
    for (int day = 0; day < numDays; day++) {
        for (int i = 0; i < NUM_CITIES; i++) {
            double tempChange = (rand() % 10 - 5) / 100.0;
            cities[i].temp += tempChange;
            if (cities[i].temp < MIN_TEMP) {
                cities[i].temp = MIN_TEMP;
            } else if (cities[i].temp > MAX_TEMP) {
                cities[i].temp = MAX_TEMP;
            }
        }
        printf("Day %d:\n", day + 1);
        for (int i = 0; i < NUM_CITIES; i++) {
            printCityInfo(&cities[i]);
        }
        printf("\n");
    }
}

void printCityInfo(const City* city) {
    printf("City: %s\n", city->name);
    printf("Latitude: %.2f\n", city->lat);
    printf("Longitude: %.2f\n", city->lon);
    printf("Temperature: %.2f\n\n", city->temp);
}