//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define NUM_DAYS 30

typedef struct {
    char name[20];
    int temperature;
    int humidity;
    int pressure;
} City;

void generateCity(City *city) {
    city->temperature = rand() % 40 + 10;
    city->humidity = rand() % 20 + 50;
    city->pressure = rand() % 30 + 70;
}

void printCity(City city) {
    printf("City: %s\n", city.name);
    printf("Temperature: %d\n", city.temperature);
    printf("Humidity: %d\n", city.humidity);
    printf("Pressure: %d\n\n", city.pressure);
}

int main() {
    srand(time(NULL));
    City cities[NUM_CITIES];
    char cityNames[NUM_CITIES][20] = {"New York", "Los Angeles", "Chicago", "Houston", "Philadelphia", "Phoenix", "San Antonio", "San Diego", "Dallas", "San Jose"};
    int i, j;

    for (i = 0; i < NUM_CITIES; i++) {
        strcpy(cities[i].name, cityNames[i]);
        generateCity(&cities[i]);
    }

    for (i = 0; i < NUM_DAYS; i++) {
        for (j = 0; j < NUM_CITIES; j++) {
            cities[j].temperature += rand() % 10 - 5;
            cities[j].humidity += rand() % 10 - 5;
            cities[j].pressure += rand() % 10 - 5;
        }
    }

    for (i = 0; i < NUM_CITIES; i++) {
        printCity(cities[i]);
    }

    return 0;
}