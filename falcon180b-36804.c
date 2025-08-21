//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_TEMPS 365

typedef struct {
    char name[20];
    int x, y;
    float temp[MAX_TEMPS];
} City;

void initCity(City *city) {
    strcpy(city->name, "Unknown");
    city->x = rand() % 1000;
    city->y = rand() % 1000;
    for (int i = 0; i < MAX_TEMPS; i++) {
        city->temp[i] = rand() % 50 + 1;
    }
}

void printCity(City city) {
    printf("City: %s\n", city.name);
    printf("Coordinates: (%d, %d)\n", city.x, city.y);
    printf("Temperatures:\n");
    for (int i = 0; i < MAX_TEMPS; i++) {
        printf("%d: %.2f\n", i + 1, city.temp[i]);
    }
}

int main() {
    srand(time(NULL));

    City cities[MAX_CITIES];
    int numCities = 0;

    while (numCities < MAX_CITIES) {
        City city;
        initCity(&city);

        int found = 0;
        for (int i = 0; i < numCities; i++) {
            if (cities[i].x == city.x && cities[i].y == city.y) {
                found = 1;
                break;
            }
        }

        if (!found) {
            cities[numCities] = city;
            numCities++;
        }
    }

    int day = 0;
    while (day < MAX_TEMPS) {
        for (int i = 0; i < numCities; i++) {
            City city = cities[i];

            for (int j = 0; j < MAX_TEMPS; j++) {
                if (j < day) {
                    city.temp[j] = city.temp[j + 1];
                } else if (j == day) {
                    city.temp[j] = rand() % 50 + 1;
                } else {
                    city.temp[j] = rand() % 50 + 1;
                }
            }
        }

        day++;
    }

    for (int i = 0; i < numCities; i++) {
        printCity(cities[i]);
    }

    return 0;
}