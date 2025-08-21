//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_HOURS 24
#define MAX_MINUTES 60
#define MAX_SECONDS 60

enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY
};

typedef struct {
    int temperature;
    int humidity;
    int precipitation;
    int windSpeed;
    int weatherType;
} Weather;

typedef struct {
    Weather weather[MAX_DAYS];
    int currentDay;
    int currentHour;
    int currentMinute;
    int currentSecond;
} Simulation;

void initializeSimulation(Simulation* sim) {
    sim->currentDay = 1;
    sim->currentHour = 0;
    sim->currentMinute = 0;
    sim->currentSecond = 0;
    for (int i = 0; i < MAX_DAYS; i++) {
        sim->weather[i].temperature = rand() % 50 + 1;
        sim->weather[i].humidity = rand() % 100;
        sim->weather[i].precipitation = rand() % 5;
        sim->weather[i].windSpeed = rand() % 20 + 1;
        sim->weather[i].weatherType = rand() % 4;
    }
}

void printWeather(Weather w) {
    switch (w.weatherType) {
        case SUNNY:
            printf("Sunny, %d degrees Celsius\n", w.temperature);
            break;
        case CLOUDY:
            printf("Cloudy, %d degrees Celsius, humidity %d%%\n", w.temperature, w.humidity);
            break;
        case RAINY:
            printf("Rainy, %d degrees Celsius, precipitation %d mm\n", w.temperature, w.precipitation);
            break;
        case SNOWY:
            printf("Snowy, %d degrees Celsius, precipitation %d mm, wind speed %d m/s\n", w.temperature, w.precipitation, w.windSpeed);
            break;
    }
}

void simulateDay(Simulation* sim) {
    for (int i = 0; i < MAX_HOURS; i++) {
        for (int j = 0; j < MAX_MINUTES; j++) {
            for (int k = 0; k < MAX_SECONDS; k++) {
                printWeather(sim->weather[sim->currentDay]);
                sim->currentSecond++;
                if (sim->currentSecond == MAX_SECONDS) {
                    sim->currentSecond = 0;
                    sim->currentMinute++;
                    if (sim->currentMinute == MAX_MINUTES) {
                        sim->currentMinute = 0;
                        sim->currentHour++;
                        if (sim->currentHour == MAX_HOURS) {
                            sim->currentHour = 0;
                            sim->currentDay++;
                            if (sim->currentDay == MAX_DAYS) {
                                sim->currentDay = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}

int main() {
    Simulation sim;
    initializeSimulation(&sim);
    while (1) {
        simulateDay(&sim);
        printf("\n");
    }
    return 0;
}