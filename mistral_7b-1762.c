//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10

typedef struct {
    float temperature;
    float humidity;
} Weather;

void initializeWeather(Weather *weather) {
    weather->temperature = 25.0;
    weather->humidity = 60.0;
}

void printWeather(Weather weather) {
    printf("Temperature: %.2f\n", weather.temperature);
    printf("Humidity: %.2f\n", weather.humidity);
}

void simulateWeather(Weather *weathers, int days) {
    srand(time(NULL));

    for (int i = 0; i < days; i++) {
        for (int j = 0; j < SIZE; j++) {
            Weather *currentWeather = &weathers[j];

            if (i % 2 == 0) { // Sunny day
                currentWeather->temperature += 1.5;
                currentWeather->humidity -= 2.0;
            } else { // Rainy day
                currentWeather->temperature -= 2.0;
                currentWeather->humidity += 5.0;

                if (rand() % 10 < 5) { // 50% chance of thunderstorm
                    currentWeather->temperature -= 5.0;
                    currentWeather->humidity += 10.0;
                }
            }
        }

        printf("\nDay %d:\n", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printWeather(weathers[j]);
        }
        printf("\n");
    }
}

int main() {
    Weather weathers[SIZE];

    for (int i = 0; i < SIZE; i++) {
        initializeWeather(&weathers[i]);
    }

    simulateWeather(weathers, 10);

    return 0;
}