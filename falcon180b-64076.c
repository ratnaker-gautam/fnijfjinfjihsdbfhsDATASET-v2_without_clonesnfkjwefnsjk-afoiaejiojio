//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CITIES 5
#define DAYS 7
#define HOURS_PER_DAY 24
#define MINUTES_PER_HOUR 60
#define SECONDS_PER_MINUTE 60

typedef struct {
    char name[20];
    int temperature[DAYS][HOURS_PER_DAY];
    int humidity[DAYS][HOURS_PER_DAY];
    int windSpeed[DAYS][HOURS_PER_DAY];
} City;

void generateRandomWeather(City* city, int day, int hour) {
    srand(time(NULL));
    city->temperature[day][hour] = rand() % 41 - 20;
    city->humidity[day][hour] = rand() % 101;
    city->windSpeed[day][hour] = rand() % 21;
}

void printWeatherReport(City* cities, int numCities, int startDay, int endDay) {
    int i, j;
    for (i = 0; i < numCities; i++) {
        printf("Weather report for %s:\n", cities[i].name);
        for (j = startDay; j <= endDay; j++) {
            printf("Day %d:\n", j);
            for (int k = 0; k < HOURS_PER_DAY; k++) {
                printf("Hour %d: Temperature %d°C, Humidity %d%%\n", k + 1, cities[i].temperature[j][k], cities[i].humidity[j][k]);
            }
        }
    }
}

int main() {
    City cities[CITIES];
    int i;

    // Initialize city names
    for (i = 0; i < CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
    }

    // Generate random weather data for each city
    for (i = 0; i < CITIES; i++) {
        for (int day = 0; day < DAYS; day++) {
            for (int hour = 0; hour < HOURS_PER_DAY; hour++) {
                generateRandomWeather(&cities[i], day, hour);
            }
        }
    }

    // Print weather reports for each city
    for (i = 0; i < CITIES; i++) {
        printWeatherReport(cities, 1, 0, DAYS - 1);
    }

    return 0;
}