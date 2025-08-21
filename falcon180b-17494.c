//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DAYS 365

struct City {
    char name[20];
    int temperature;
    int humidity;
};

struct WeatherData {
    int year;
    int month;
    int day;
    struct City cities[MAX_CITIES];
};

void generateWeather(struct City *city) {
    int temperature = rand() % 41 - 20;
    int humidity = rand() % 81;

    city->temperature = temperature;
    city->humidity = humidity;
}

void printWeather(struct City city) {
    printf("City: %s\n", city.name);
    printf("Temperature: %d°C\n", city.temperature);
    printf("Humidity: %d%%\n\n", city.humidity);
}

void generateWeatherData(struct WeatherData *data) {
    srand(time(NULL));

    for (int i = 0; i < MAX_CITIES; i++) {
        generateWeather(&data->cities[i]);
    }
}

void printWeatherData(struct WeatherData data) {
    for (int i = 0; i < MAX_CITIES; i++) {
        printWeather(data.cities[i]);
    }
}

int main() {
    struct WeatherData weatherData;

    generateWeatherData(&weatherData);
    printWeatherData(weatherData);

    return 0;
}