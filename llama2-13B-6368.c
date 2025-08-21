//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define WEATHER_TYPES 5
#define CITY_NAME_LEN 20

typedef struct {
    char name[CITY_NAME_LEN];
    int temperature;
    int humidity;
    int windSpeed;
    int weatherType;
} weather_data_t;

weather_data_t weatherData[5];

void initWeatherData(void);
void printWeather(void);
void simulateWeather(void);

int main(void) {
    initWeatherData();
    simulateWeather();
    printWeather();
    return 0;
}

void initWeatherData(void) {
    int i;
    for (i = 0; i < 5; i++) {
        weatherData[i].temperature = (int)(rand() % 30) + 20;
        weatherData[i].humidity = (int)(rand() % 100) + 50;
        weatherData[i].windSpeed = (int)(rand() % 10) + 5;
        weatherData[i].weatherType = (int)(rand() % WEATHER_TYPES);
        printf("Weather data initialized for city %s\n", weatherData[i].name);
    }
}

void printWeather(void) {
    int i;
    for (i = 0; i < 5; i++) {
        printf("%d. %s: Temperature: %d°C, Humidity: %d%, Wind Speed: %d km/h, Weather Type: %d\n",
               i + 1, weatherData[i].name, weatherData[i].temperature, weatherData[i].humidity, weatherData[i].windSpeed, weatherData[i].weatherType);
    }
}

void simulateWeather(void) {
    int i;
    for (i = 0; i < 5; i++) {
        switch (weatherData[i].weatherType) {
            case 1: // Sunny
                weatherData[i].temperature += (int)(rand() % 5) + 2;
                break;
            case 2: // Cloudy
                weatherData[i].temperature -= (int)(rand() % 5) + 2;
                break;
            case 3: // Rainy
                weatherData[i].temperature -= (int)(rand() % 10) + 5;
                break;
            case 4: // Snowy
                weatherData[i].temperature -= (int)(rand() % 15) + 10;
                break;
            default:
                break;
        }
    }
}