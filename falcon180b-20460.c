//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 50
#define WEATHER_TYPES 5

typedef struct {
    char name[20];
    int x;
    int y;
} City;

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int precipitation;
} Weather;

City cities[MAX_CITIES];
Weather weather[MAX_CITIES];

void generateCities() {
    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
        sprintf(cities[i].name, "City %d", i + 1);
    }
}

void generateWeather() {
    for (int i = 0; i < MAX_CITIES; i++) {
        weather[i].temperature = rand() % 40 + 10;
        weather[i].humidity = rand() % 90;
        weather[i].windSpeed = rand() % 20 + 5;
        weather[i].precipitation = rand() % 10;
    }
}

void printWeather() {
    for (int i = 0; i < MAX_CITIES; i++) {
        printf("City: %s\n", cities[i].name);
        printf("Temperature: %d\n", weather[i].temperature);
        printf("Humidity: %d%%\n", weather[i].humidity);
        printf("Wind Speed: %d km/h\n", weather[i].windSpeed);
        printf("Precipitation: %d mm\n\n", weather[i].precipitation);
    }
}

int main() {
    srand(time(NULL));
    generateCities();
    generateWeather();
    printWeather();
    return 0;
}