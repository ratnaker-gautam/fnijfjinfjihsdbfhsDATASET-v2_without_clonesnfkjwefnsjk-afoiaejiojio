//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define TEMP_RANGE 50

// Struct to hold city data
typedef struct {
    char name[20];
    int temperature;
    int humidity;
} City;

// Function prototypes
void generateCities(City cities[]);
void printCity(const City *city);
void updateWeather(City cities[]);

int main() {
    City cities[NUM_CITIES];
    generateCities(cities);

    while (1) {
        system("clear");
        printf("Weather Simulation by Alan Turing\n");
        for (int i = 0; i < NUM_CITIES; i++) {
            printCity(&cities[i]);
        }
        updateWeather(cities);
        sleep(5);
    }

    return 0;
}

void generateCities(City cities[]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].temperature = rand() % TEMP_RANGE - TEMP_RANGE / 2;
        cities[i].humidity = rand() % 101;
    }
}

void printCity(const City *city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %d°C\n", city->temperature);
    printf("Humidity: %d%%\n\n", city->humidity);
}

void updateWeather(City cities[]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].temperature += rand() % 5 - 2;
        if (cities[i].temperature < 0) {
            cities[i].temperature = 0;
        } else if (cities[i].temperature > TEMP_RANGE) {
            cities[i].temperature = TEMP_RANGE;
        }

        cities[i].humidity += rand() % 10 - 5;
        if (cities[i].humidity < 0) {
            cities[i].humidity = 0;
        } else if (cities[i].humidity > 100) {
            cities[i].humidity = 100;
        }
    }
}