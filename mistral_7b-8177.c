//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5

typedef struct Weather {
    float temperature;
    float humidity;
    float pressure;
} Weather;

void createWeatherData(Weather* weatherData);
void printWeatherData(const Weather* weatherData);
void updateWeatherData(Weather* weatherData, float deltaTime);

int main() {
    srand(time(NULL));
    Weather weather[SIZE];

    for (int i = 0; i < SIZE; i++) {
        createWeatherData(&weather[i]);
        printf("\nCity %d Initial Weather Data:\n", i + 1);
        printWeatherData(&weather[i]);
    }

    float deltaTime = 0.1;

    for (int i = 0; i < SIZE; i++) {
        printf("\nCity %d Weather After %f Seconds:\n", i + 1, deltaTime);
        updateWeatherData(&weather[i], deltaTime);
        printWeatherData(&weather[i]);
    }

    return 0;
}

void createWeatherData(Weather* weatherData) {
    weatherData->temperature = (rand() % 30 + 20) / 10.0;
    weatherData->humidity = rand() % 101;
    weatherData->pressure = rand() % 1010 + 990.0;
}

void printWeatherData(const Weather* weatherData) {
    printf("Temperature: %.2f\n", weatherData->temperature);
    printf("Humidity: %.2f %%\n", weatherData->humidity);
    printf("Pressure: %.2f hPa\n", weatherData->pressure);
}

void updateWeatherData(Weather* weatherData, float deltaTime) {
    weatherData->temperature += ((rand() % 3 - 1) * 0.01) * deltaTime;
    weatherData->humidity += ((rand() % 5 - 2) * 0.01) * deltaTime;
    weatherData->pressure += ((rand() % 5 - 2) * 0.01) * deltaTime;
}