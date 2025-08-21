//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_CITIES 10
#define MAX_DAYS 30

struct City {
    char name[20];
    int x;
    int y;
};

struct Day {
    int temperature[MAX_CITIES];
    int precipitation[MAX_CITIES];
};

void generateCities(struct City cities[MAX_CITIES]) {
    for (int i = 0; i < MAX_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i+1);
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
    }
}

void simulateWeather(struct City cities[MAX_CITIES], struct Day weather[MAX_DAYS]) {
    for (int day = 0; day < MAX_DAYS; day++) {
        for (int city = 0; city < MAX_CITIES; city++) {
            weather[day].temperature[city] = rand() % 41 - 20;
            weather[day].precipitation[city] = rand() % 101;
        }
    }
}

void printWeather(struct City cities[MAX_CITIES], struct Day weather[MAX_DAYS]) {
    for (int day = 0; day < MAX_DAYS; day++) {
        printf("Day %d:\n", day+1);
        for (int city = 0; city < MAX_CITIES; city++) {
            printf("City %s: %d degrees, %d%% chance of precipitation\n", cities[city].name, weather[day].temperature[city], weather[day].precipitation[city]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    struct City cities[MAX_CITIES];
    generateCities(cities);

    struct Day weather[MAX_DAYS];
    simulateWeather(cities, weather);

    printWeather(cities, weather);

    return 0;
}