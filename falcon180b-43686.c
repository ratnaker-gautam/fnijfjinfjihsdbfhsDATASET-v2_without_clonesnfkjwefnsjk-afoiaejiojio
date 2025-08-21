//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define NUM_DAYS 7

typedef struct {
    char name[20];
    int x, y;
    int temp[NUM_DAYS];
    int humidity[NUM_DAYS];
    int pressure[NUM_DAYS];
} City;

void init_cities(City cities[NUM_CITIES]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
        for (int j = 0; j < NUM_DAYS; j++) {
            cities[i].temp[j] = rand() % 31 - 15;
            cities[i].humidity[j] = rand() % 101;
            cities[i].pressure[j] = rand() % 101;
        }
    }
}

void print_city(City city) {
    printf("Name: %s\n", city.name);
    printf("Coordinates: (%d, %d)\n", city.x, city.y);
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("Day %d:\n", i + 1);
        printf("Temperature: %d°C\n", city.temp[i]);
        printf("Humidity: %d%%\n", city.humidity[i]);
        printf("Pressure: %d hPa\n\n", city.pressure[i]);
    }
}

void print_cities(City cities[NUM_CITIES]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        print_city(cities[i]);
    }
}

int main() {
    City cities[NUM_CITIES];
    init_cities(cities);
    print_cities(cities);
    return 0;
}