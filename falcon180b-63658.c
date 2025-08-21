//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITY 100
#define MAX_DAY 365

typedef struct {
    char name[20];
    int temperature;
    int humidity;
} City;

void init(City *cities) {
    for (int i = 0; i < MAX_CITY; i++) {
        cities[i].temperature = 0;
        cities[i].humidity = 0;
    }
}

void generate_weather(City *cities) {
    for (int i = 0; i < MAX_CITY; i++) {
        cities[i].temperature = rand() % 40 + 1;
        cities[i].humidity = rand() % 100;
    }
}

void print_weather(City *cities) {
    for (int i = 0; i < MAX_CITY; i++) {
        printf("%s: Temperature %d°C, Humidity %d%%\n", cities[i].name, cities[i].temperature, cities[i].humidity);
    }
}

int main() {
    City cities[MAX_CITY];

    init(cities);
    generate_weather(cities);

    for (int day = 1; day <= MAX_DAY; day++) {
        printf("Day %d\n", day);
        print_weather(cities);
        printf("\n");
        if (day % 7 == 0) {
            generate_weather(cities);
        }
    }

    return 0;
}