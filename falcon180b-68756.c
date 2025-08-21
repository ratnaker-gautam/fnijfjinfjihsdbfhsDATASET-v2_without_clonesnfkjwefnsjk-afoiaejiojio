//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define NUM_DAYS 30

typedef struct {
    char name[20];
    int temperature;
    int humidity;
} City;

void generate_weather(City cities[], int num_cities, int num_days) {
    srand(time(NULL));

    for (int i = 0; i < num_cities; i++) {
        cities[i].temperature = rand() % 41 - 20;
        cities[i].humidity = rand() % 101;
    }

    for (int day = 0; day < num_days; day++) {
        for (int i = 0; i < num_cities; i++) {
            cities[i].temperature += rand() % 5 - 2;
            cities[i].humidity += rand() % 5 - 2;
        }
    }
}

void print_weather(City cities[], int num_cities, int num_days) {
    for (int day = 0; day < num_days; day++) {
        printf("\nDay %d:\n", day + 1);
        for (int i = 0; i < num_cities; i++) {
            printf("City %s: Temperature %d°C, Humidity %d%%\n", cities[i].name, cities[i].temperature, cities[i].humidity);
        }
    }
}

int main() {
    City cities[NUM_CITIES];

    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
    }

    generate_weather(cities, NUM_CITIES, NUM_DAYS);
    print_weather(cities, NUM_CITIES, NUM_DAYS);

    return 0;
}