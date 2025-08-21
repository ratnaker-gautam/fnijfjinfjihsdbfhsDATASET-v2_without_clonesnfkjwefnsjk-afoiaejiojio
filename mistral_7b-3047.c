//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 51
#define MIN_TEMP -50
#define MAX_TEMP 50
#define MIN_PRESURE 800
#define MAX_PRESURE 1200
#define MIN_HUMIDITY 10
#define MAX_HUMIDITY 100

typedef struct {
    float temp;
    int pressure;
    int humidity;
} Weather;

void initializeWeatherData(Weather data[SIZE]);
void printWeatherData(const Weather data[SIZE]);
float randomNumber(float min, float max);
int randomInt(int min, int max);
void updateWeatherData(Weather data[SIZE]);
void printHeading();

int main() {
    srand(time(NULL));
    Weather weatherData[SIZE];

    initializeWeatherData(weatherData);

    for (int i = 0; i < 10; i++) {
        printHeading();
        updateWeatherData(weatherData);
        printWeatherData(weatherData);
        system("pause");
    }

    return 0;
}

void initializeWeatherData(Weather data[SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        data[i].temp = MIN_TEMP;
        data[i].pressure = randomInt(MIN_PRESURE, MAX_PRESURE);
        data[i].humidity = randomInt(MIN_HUMIDITY, MAX_HUMIDITY);
    }
}

void printWeatherData(const Weather data[SIZE]) {
    printf("+--------------------------------------+\n");
    printf("|              Weather Report           |\n");
    printf("+--------------------------------------+\n");

    for (int i = 0; i < SIZE; i++) {
        printf("| %d. Temperature: %.2f°C, Pressure: %d hPa, Humidity: %d%% |\n", i + 1, data[i].temp, data[i].pressure, data[i].humidity);
    }

    printf("+--------------------------------------+\n");
}

float randomNumber(float min, float max) {
    return rand() / (float)RAND_MAX * (max - min) + min;
}

int randomInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void updateWeatherData(Weather data[SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        data[i].temp = randomNumber(MIN_TEMP, MAX_TEMP);
        data[i].pressure = randomInt(MIN_PRESURE, MAX_PRESURE);
        data[i].humidity = randomInt(MIN_HUMIDITY, MAX_HUMIDITY);
    }
}

void printHeading() {
    printf("+--------------------------------------+\n");
    printf("|               Future Weather          |\n");
    printf("|                                      |\n");
    printf("| Simulating %d weather reports          |\n", SIZE);
    printf("+--------------------------------------+\n");
}