//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_DAYS 365
#define MAX_TEMPERATURES 50

struct City {
    char name[50];
    int x;
    int y;
};

struct Temperature {
    int day;
    int temperature;
};

void generateRandomCity(struct City* city) {
    city->x = rand() % 100;
    city->y = rand() % 100;
    sprintf(city->name, "City %d", rand() % 100);
}

void generateRandomTemperatures(struct Temperature* temperatures, int numTemperatures) {
    for (int i = 0; i < numTemperatures; i++) {
        temperatures[i].day = rand() % MAX_DAYS;
        temperatures[i].temperature = rand() % MAX_TEMPERATURES;
    }
}

void printCity(struct City city) {
    printf("City: %s\n", city.name);
    printf("Coordinates: (%d, %d)\n", city.x, city.y);
}

void printTemperature(struct Temperature temperature) {
    printf("Day %d: %d degrees\n", temperature.day, temperature.temperature);
}

int main() {
    srand(time(NULL));

    struct City cities[MAX_CITIES];
    int numCities = rand() % MAX_CITIES + 1;

    for (int i = 0; i < numCities; i++) {
        generateRandomCity(&cities[i]);
        printf("Generated city: ");
        printCity(cities[i]);
    }

    struct Temperature temperatures[MAX_DAYS * numCities];
    int numTemperatures = rand() % (MAX_DAYS * numCities) + 1;

    generateRandomTemperatures(temperatures, numTemperatures);

    for (int i = 0; i < numTemperatures; i++) {
        int day = temperatures[i].day;
        int temperature = temperatures[i].temperature;

        for (int j = 0; j < numCities; j++) {
            if (day >= cities[j].x && day <= cities[j].y) {
                printf("City %s experienced %d degrees on day %d\n", cities[j].name, temperature, day);
            }
        }
    }

    return 0;
}