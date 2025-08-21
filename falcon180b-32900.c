//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define NUM_WEATHER_TYPES 4

struct City {
    char name[30];
    int temperature;
    int humidity;
    char weather[20];
};

void generateWeather(struct City *city) {
    int randomWeather = rand() % NUM_WEATHER_TYPES;
    switch(randomWeather) {
        case 0:
            strcpy(city->weather, "Sunny");
            break;
        case 1:
            strcpy(city->weather, "Rainy");
            break;
        case 2:
            strcpy(city->weather, "Cloudy");
            break;
        case 3:
            strcpy(city->weather, "Stormy");
            break;
    }
}

void printCity(struct City city) {
    printf("City: %s\n", city.name);
    printf("Temperature: %d degrees\n", city.temperature);
    printf("Humidity: %d%%\n", city.humidity);
    printf("Weather: %s\n\n", city.weather);
}

int main() {
    struct City cities[NUM_CITIES];
    srand(time(NULL));
    for(int i = 0; i < NUM_CITIES; i++) {
        strcpy(cities[i].name, "City ");
        cities[i].name[6] = '0' + i;
        cities[i].temperature = rand() % 101;
        cities[i].humidity = rand() % 101;
        generateWeather(&cities[i]);
    }
    for(int i = 0; i < NUM_CITIES; i++) {
        printCity(cities[i]);
    }
    return 0;
}