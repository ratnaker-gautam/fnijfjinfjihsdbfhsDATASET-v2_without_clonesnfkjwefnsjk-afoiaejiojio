//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_WEATHER_TYPES 10
#define MAX_DAYS 365

typedef struct {
    char name[50];
    int x;
    int y;
} City;

typedef struct {
    char name[20];
    int icon;
} WeatherType;

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    WeatherType type;
} Weather;

City cities[MAX_CITIES];
WeatherType weatherTypes[MAX_WEATHER_TYPES];
Weather weather[MAX_DAYS][MAX_CITIES];

void generateCities() {
    int i;
    for (i = 0; i < MAX_CITIES; i++) {
        cities[i].x = rand() % 1000;
        cities[i].y = rand() % 1000;
        sprintf(cities[i].name, "City %d", i + 1);
    }
}

void generateWeatherTypes() {
    int i;
    for (i = 0; i < MAX_WEATHER_TYPES; i++) {
        weatherTypes[i].name[0] = '0' + i;
        weatherTypes[i].icon = i;
    }
}

void generateWeather() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_DAYS; i++) {
        for (j = 0; j < MAX_CITIES; j++) {
            weather[i][j].temperature = rand() % 41 - 20;
            weather[i][j].humidity = rand() % 101;
            weather[i][j].windSpeed = rand() % 21;
            weather[i][j].type = weatherTypes[rand() % MAX_WEATHER_TYPES];
        }
    }
}

void printCityWeather(int cityIndex) {
    printf("City: %s\n", cities[cityIndex].name);
    printf("Weather: %c, %d°C, %d%% humidity, %d m/s wind\n",
           weather[0][cityIndex].type.name[0],
           weather[0][cityIndex].temperature,
           weather[0][cityIndex].humidity,
           weather[0][cityIndex].windSpeed);
}

int main() {
    int i, j;
    generateCities();
    generateWeatherTypes();
    generateWeather();
    printf("Enter city index: ");
    scanf("%d", &i);
    if (i >= 0 && i < MAX_CITIES) {
        printCityWeather(i);
    } else {
        printf("Invalid city index.\n");
    }
    return 0;
}