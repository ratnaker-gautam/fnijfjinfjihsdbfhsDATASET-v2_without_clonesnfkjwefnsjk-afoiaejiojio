//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WEATHER_MAX 10
#define WEATHER_MIN 0

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
} weather_t;

weather_t weather[WEATHER_MAX];
int weatherSize = 0;

void initWeather() {
    int i;
    for (i = 0; i < WEATHER_MAX; i++) {
        weather[i].temperature = (int)(rand() % 100) + WEATHER_MIN;
        weather[i].humidity = (int)(rand() % 100) + WEATHER_MIN;
        weather[i].windSpeed = (int)(rand() % 100) + WEATHER_MIN;
    }
    weatherSize = WEATHER_MAX;
}

void updateWeather() {
    int i;
    for (i = 0; i < weatherSize; i++) {
        if (weather[i].temperature > 30) {
            weather[i].temperature -= 2;
        } else if (weather[i].temperature < 10) {
            weather[i].temperature += 2;
        }
        if (weather[i].humidity > 60) {
            weather[i].humidity -= 5;
        } else if (weather[i].humidity < 20) {
            weather[i].humidity += 5;
        }
        if (weather[i].windSpeed > 20) {
            weather[i].windSpeed -= 2;
        } else if (weather[i].windSpeed < 5) {
            weather[i].windSpeed += 2;
        }
    }
}

void printWeather() {
    int i;
    for (i = 0; i < weatherSize; i++) {
        printf("Weather %d: Temperature %d°C, Humidity %d%, Wind Speed %d km/h\n", i, weather[i].temperature, weather[i].humidity, weather[i].windSpeed);
    }
}

int main() {
    initWeather();
    updateWeather();
    printWeather();
    return 0;
}