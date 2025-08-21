//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_TEMP 100
#define MIN_TEMP -100

// Structure for city
typedef struct {
    char name[50];
    int temp;
} City;

// Function to initialize city temperature
void initCity(City *c) {
    c->temp = rand() % MAX_TEMP + MIN_TEMP;
}

// Function to print city temperature
void printCity(City c) {
    printf("%s : %d degrees\n", c.name, c.temp);
}

// Function to update city temperature
void updateCity(City *c) {
    c->temp += rand() % 10 - 5; // Randomly increase or decrease temperature by 5 degrees
    if(c->temp > MAX_TEMP) {
        c->temp = MAX_TEMP;
    } else if(c->temp < MIN_TEMP) {
        c->temp = MIN_TEMP;
    }
}

// Function to simulate weather for all cities
void simulateWeather(City cities[], int numCities) {
    int i;
    for(i = 0; i < numCities; i++) {
        updateCity(&cities[i]);
        printCity(cities[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator with current time

    City cities[MAX_CITIES];
    int numCities = rand() % MAX_CITIES + 1; // Randomly choose number of cities between 1 and 10

    printf("Simulating weather for %d cities:\n", numCities);

    int i;
    for(i = 0; i < numCities; i++) {
        initCity(&cities[i]);
        printf("Initial temperature of %s is %d degrees\n", cities[i].name, cities[i].temp);
    }

    simulateWeather(cities, numCities);

    return 0;
}