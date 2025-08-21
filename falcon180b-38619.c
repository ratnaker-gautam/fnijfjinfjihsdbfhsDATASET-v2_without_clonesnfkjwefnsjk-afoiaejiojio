//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Claude Shannon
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

void generate_random_city(City *city) {
    city->temperature = rand() % 40 + 1;
    city->humidity = rand() % 101;
    city->pressure = rand() % 101;
}

void print_city(City city) {
    printf("City: %s\n", city.name);
    printf("Temperature: %d\n", city.temperature);
    printf("Humidity: %d\n", city.humidity);
    printf("Pressure: %d\n", city.pressure);
}

int main() {
    srand(time(NULL));

    City cities[NUM_CITIES];
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].temperature = 0;
        cities[i].humidity = 0;
        cities[i].pressure = 0;
    }

    for (int i = 0; i < NUM_CITIES; i++) {
        generate_random_city(&cities[i]);
        printf("Generated city %d:\n", i + 1);
        print_city(cities[i]);
    }

    int num_days_to_simulate = NUM_DAYS;
    while (num_days_to_simulate > 0) {
        for (int i = 0; i < NUM_CITIES; i++) {
            cities[i].temperature += rand() % 5 - 2;
            cities[i].humidity += rand() % 5 - 2;
            cities[i].pressure += rand() % 5 - 2;
        }
        printf("Simulated %d days.\n", num_days_to_simulate);
        for (int i = 0; i < NUM_CITIES; i++) {
            print_city(cities[i]);
        }
        num_days_to_simulate--;
    }

    return 0;
}