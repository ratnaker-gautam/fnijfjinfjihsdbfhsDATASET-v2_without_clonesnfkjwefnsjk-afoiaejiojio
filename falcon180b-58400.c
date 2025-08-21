//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5

typedef struct {
    char name[20];
    double latitude;
    double longitude;
    int population;
    int temperature;
    int humidity;
} City;

City cities[NUM_CITIES] = {
    {"New York", 40.7128, -74.0060, 8000000, 20, 60},
    {"Los Angeles", 34.0522, -118.2437, 4000000, 25, 50},
    {"Chicago", 41.8781, -87.6298, 3000000, 15, 70},
    {"Houston", 29.7604, -95.3698, 2500000, 30, 80},
    {"Philadelphia", 39.9526, -75.1652, 2000000, 18, 65}
};

void generateWeather(City *city) {
    srand(time(NULL));
    city->temperature = rand() % 41 + 5;
    city->humidity = rand() % 81 + 20;
}

void printCityWeather(City *city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %.2f°C\n", city->temperature);
    printf("Humidity: %.2f%%\n\n", city->humidity);
}

void printWeatherReport() {
    printf("Weather Report:\n");
    for (int i = 0; i < NUM_CITIES; i++) {
        printCityWeather(&cities[i]);
    }
}

int main() {
    printf("Welcome to the Weather Simulation!\n");
    for (int i = 0; i < NUM_CITIES; i++) {
        generateWeather(&cities[i]);
    }
    printWeatherReport();
    return 0;
}