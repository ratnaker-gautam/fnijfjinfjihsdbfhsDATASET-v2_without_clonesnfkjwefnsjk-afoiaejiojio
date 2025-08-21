//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_DAYS 30

struct City {
    char name[50];
    int temperature[MAX_DAYS];
    int precipitation[MAX_DAYS];
    int humidity[MAX_DAYS];
};

void generateCities(struct City cities[], int numCities) {
    char *names[] = {"New York", "Los Angeles", "Chicago", "Houston", "Philadelphia", "Phoenix", "San Antonio", "San Diego", "Dallas", "San Jose"};
    for (int i = 0; i < numCities; i++) {
        strcpy(cities[i].name, names[i]);
        for (int j = 0; j < MAX_DAYS; j++) {
            cities[i].temperature[j] = rand() % 101 - 50;
            cities[i].precipitation[j] = rand() % 101;
            cities[i].humidity[j] = rand() % 101;
        }
    }
}

void printCityWeather(struct City city) {
    printf("City: %s\n", city.name);
    printf("Temperature:\n");
    for (int i = 0; i < MAX_DAYS; i++) {
        printf("%d ", city.temperature[i]);
    }
    printf("\n");
    printf("Precipitation:\n");
    for (int i = 0; i < MAX_DAYS; i++) {
        printf("%d ", city.precipitation[i]);
    }
    printf("\n");
    printf("Humidity:\n");
    for (int i = 0; i < MAX_DAYS; i++) {
        printf("%d ", city.humidity[i]);
    }
    printf("\n\n");
}

void printWeatherReport(struct City cities[], int numCities) {
    printf("Weather Report\n");
    for (int i = 0; i < numCities; i++) {
        printf("City %d: %s\n", i+1, cities[i].name);
        printCityWeather(cities[i]);
    }
}

int main() {
    srand(time(NULL));
    struct City cities[MAX_CITIES];
    int numCities = rand() % MAX_CITIES + 1;
    generateCities(cities, numCities);
    printWeatherReport(cities, numCities);
    return 0;
}