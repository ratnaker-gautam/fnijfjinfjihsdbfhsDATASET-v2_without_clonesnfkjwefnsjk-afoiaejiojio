//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define NUM_DAYS 365

struct City {
    char name[50];
    int temp;
    int humidity;
};

struct Day {
    int day;
    struct City cities[NUM_CITIES];
};

void init_cities(struct City cities[]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i+1);
        cities[i].temp = rand() % 101;
        cities[i].humidity = rand() % 101;
    }
}

void print_cities(struct City cities[]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        printf("City: %s\n", cities[i].name);
        printf("Temperature: %d\n", cities[i].temp);
        printf("Humidity: %d\n\n", cities[i].humidity);
    }
}

void simulate_weather(struct City cities[], int days) {
    for (int i = 0; i < days; i++) {
        for (int j = 0; j < NUM_CITIES; j++) {
            cities[j].temp += rand() % 11 - 5;
            cities[j].humidity += rand() % 11 - 5;
        }
    }
}

void main() {
    srand(time(NULL));
    struct Day days[NUM_DAYS];
    struct City cities[NUM_CITIES];

    init_cities(cities);
    printf("Initial weather conditions:\n");
    print_cities(cities);

    for (int i = 0; i < NUM_DAYS; i++) {
        simulate_weather(cities, 1);
        days[i].day = i+1;
        for (int j = 0; j < NUM_CITIES; j++) {
            days[i].cities[j] = cities[j];
        }
    }

    printf("\nWeather conditions after %d days:\n", NUM_DAYS);
    for (int i = 0; i < NUM_DAYS; i++) {
        print_cities(days[i].cities);
    }
}