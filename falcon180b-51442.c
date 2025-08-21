//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define NUM_DAYS 7
#define MIN_TEMP -10
#define MAX_TEMP 40
#define MIN_HUMIDITY 10
#define MAX_HUMIDITY 90
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 50

struct City {
    char name[20];
    int temperature;
    int humidity;
    int wind_speed;
};

void generate_random_weather(struct City *cities, int num_cities, int num_days) {
    srand(time(NULL));

    for (int i = 0; i < num_cities; i++) {
        for (int j = 0; j < num_days; j++) {
            cities[i].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
            cities[i].humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
            cities[i].wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
        }
    }
}

void print_weather(struct City *cities, int num_cities, int num_days) {
    for (int i = 0; i < num_cities; i++) {
        printf("City %s:\n", cities[i].name);

        for (int j = 0; j < num_days; j++) {
            printf("Day %d: Temperature - %dC, Humidity - %d%%\n", j + 1, cities[i].temperature, cities[i].humidity);
        }
    }
}

int main() {
    struct City cities[NUM_CITIES];

    generate_random_weather(cities, NUM_CITIES, NUM_DAYS);

    printf("Weather forecast for the next 7 days:\n");
    print_weather(cities, NUM_CITIES, NUM_DAYS);

    return 0;
}