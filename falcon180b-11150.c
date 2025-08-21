//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define NUM_WEATHER_TYPES 4
#define NUM_HOURS_IN_DAY 24

// Define structures for city and weather data
typedef struct {
    char name[20];
    int temperature;
    int humidity;
    int windSpeed;
} City;

typedef struct {
    int type;
    int intensity;
} Weather;

// Function prototypes
void generateRandomWeather(Weather* weather);
void updateWeather(Weather* weather, int hours);
void updateCityWeather(City* city, Weather* weather);
void printCityWeather(City* city);

int main() {
    srand(time(NULL));

    // Initialize weather for each city
    City cities[NUM_CITIES];
    Weather weather[NUM_CITIES];

    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        generateRandomWeather(&weather[i]);
        updateCityWeather(&cities[i], &weather[i]);
    }

    // Simulate weather changes over time
    for (int hour = 0; hour < NUM_HOURS_IN_DAY; hour++) {
        for (int i = 0; i < NUM_CITIES; i++) {
            updateWeather(&weather[i], 1);
            updateCityWeather(&cities[i], &weather[i]);
        }

        printf("Weather report at hour %d:\n", hour + 1);
        for (int i = 0; i < NUM_CITIES; i++) {
            printCityWeather(&cities[i]);
        }
        printf("\n");
    }

    return 0;
}

void generateRandomWeather(Weather* weather) {
    weather->type = rand() % NUM_WEATHER_TYPES;
    weather->intensity = rand() % 101;
}

void updateWeather(Weather* weather, int hours) {
    int change = rand() % 41 - 20;
    weather->intensity += change;

    if (weather->intensity < 0) {
        weather->intensity = 0;
    } else if (weather->intensity > 100) {
        weather->intensity = 100;
    }
}

void updateCityWeather(City* city, Weather* weather) {
    city->temperature = weather->intensity;
    city->humidity = rand() % 101;
    city->windSpeed = rand() % 101;
}

void printCityWeather(City* city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %d\n", city->temperature);
    printf("Humidity: %d%%\n", city->humidity);
    printf("Wind Speed: %d km/h\n", city->windSpeed);
    printf("\n");
}