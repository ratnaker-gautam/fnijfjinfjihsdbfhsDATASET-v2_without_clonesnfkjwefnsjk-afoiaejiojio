//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITY 10
#define MAX_DAY 30

struct City {
    char name[20];
    int temperature;
    int humidity;
};

void generateCity(struct City *city) {
    srand(time(NULL));
    city->temperature = rand() % 50 + 1;
    city->humidity = rand() % 101;
    sprintf(city->name, "City %d", rand() % MAX_CITY + 1);
}

void displayCity(struct City *city) {
    printf("City name: %s\n", city->name);
    printf("Temperature: %d degrees Celsius\n", city->temperature);
    printf("Humidity: %d%%\n\n", city->humidity);
}

int main() {
    struct City cities[MAX_CITY];
    int numCities = rand() % MAX_CITY + 1;

    for (int i = 0; i < numCities; i++) {
        generateCity(&cities[i]);
    }

    int numDays = rand() % MAX_DAY + 1;

    for (int day = 1; day <= numDays; day++) {
        for (int i = 0; i < numCities; i++) {
            cities[i].temperature += rand() % 10 - 5;
            cities[i].humidity += rand() % 10;

            if (cities[i].temperature > 40) {
                cities[i].temperature = 40;
            } else if (cities[i].temperature < 1) {
                cities[i].temperature = 1;
            }

            if (cities[i].humidity > 100) {
                cities[i].humidity = 100;
            } else if (cities[i].humidity < 0) {
                cities[i].humidity = 0;
            }
        }

        printf("Day %d weather report:\n", day);
        for (int i = 0; i < numCities; i++) {
            displayCity(&cities[i]);
        }
        printf("\n");
    }

    return 0;
}