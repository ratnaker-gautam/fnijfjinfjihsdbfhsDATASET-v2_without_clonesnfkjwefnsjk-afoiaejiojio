//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAY 86400 // seconds in a day
#define N_CITIES 10
#define N_DAYS 30

struct City {
    char name[20];
    int temperature;
    int humidity;
    int windSpeed;
};

void generateWeather(struct City* city, int day) {
    int temp = rand() % 40 + 10; // random temperature between 10 and 50 degrees Celsius
    int humidity = rand() % 100; // random humidity between 0 and 100%
    int windSpeed = rand() % 20 + 1; // random wind speed between 1 and 20 meters per second

    city->temperature = temp;
    city->humidity = humidity;
    city->windSpeed = windSpeed;
}

void printWeather(struct City* city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %d degrees Celsius\n", city->temperature);
    printf("Humidity: %d%%\n", city->humidity);
    printf("Wind Speed: %d m/s\n\n", city->windSpeed);
}

void simulateWeather(struct City* cities, int nCities, int nDays) {
    srand(time(NULL));

    for (int i = 0; i < nCities; i++) {
        printf("Initial weather for %s:\n", cities[i].name);
        printWeather(&cities[i]);
    }

    for (int day = 1; day <= nDays; day++) {
        printf("Day %d:\n", day);

        for (int i = 0; i < nCities; i++) {
            generateWeather(&cities[i], day);
            printWeather(&cities[i]);
        }

        printf("\n");
    }
}

int main() {
    struct City cities[N_CITIES];

    strcpy(cities[0].name, "New York");
    strcpy(cities[1].name, "Los Angeles");
    strcpy(cities[2].name, "Chicago");
    strcpy(cities[3].name, "Houston");
    strcpy(cities[4].name, "Phoenix");
    strcpy(cities[5].name, "Philadelphia");
    strcpy(cities[6].name, "San Antonio");
    strcpy(cities[7].name, "San Diego");
    strcpy(cities[8].name, "Dallas");
    strcpy(cities[9].name, "San Jose");

    simulateWeather(cities, N_CITIES, N_DAYS);

    return 0;
}