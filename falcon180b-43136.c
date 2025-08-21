//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define MAX_TEMP 100
#define MIN_TEMP 0

typedef struct {
    char name[20];
    int temperature;
    int humidity;
} City;

void update_weather(City *cities, int num_cities) {
    for (int i = 0; i < num_cities; i++) {
        City *city = &cities[i];
        if (city->temperature >= MAX_TEMP) {
            city->temperature = MAX_TEMP;
        } else if (city->temperature <= MIN_TEMP) {
            city->temperature = MIN_TEMP;
        } else {
            city->temperature += rand() % 5 - 2;
        }
        city->humidity += rand() % 10;
    }
}

void print_weather(City *cities, int num_cities) {
    for (int i = 0; i < num_cities; i++) {
        City *city = &cities[i];
        printf("%s: %d°C, %d%% humidity\n", city->name, city->temperature, city->humidity);
    }
}

int main() {
    srand(time(NULL));

    City cities[NUM_CITIES];
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        cities[i].humidity = rand() % 101;
        sprintf(cities[i].name, "City %d", i + 1);
    }

    while (1) {
        update_weather(cities, NUM_CITIES);
        print_weather(cities, NUM_CITIES);
        sleep(5);
    }

    return 0;
}