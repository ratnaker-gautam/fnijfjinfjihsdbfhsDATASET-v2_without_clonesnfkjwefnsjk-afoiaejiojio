//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RAIN 100
#define MAX_TEMP 100
#define MAX_HUMIDITY 100
#define MAX_WIND 100

struct Weather {
    int rain;
    int temp;
    int humidity;
    int wind;
};

void initializeWeather(struct Weather* weather) {
    weather->rain = rand() % MAX_RAIN;
    weather->temp = rand() % MAX_TEMP;
    weather->humidity = rand() % MAX_HUMIDITY;
    weather->wind = rand() % MAX_WIND;
}

void printWeather(struct Weather weather) {
    printf("Rain: %d\n", weather.rain);
    printf("Temperature: %d\n", weather.temp);
    printf("Humidity: %d\n", weather.humidity);
    printf("Wind: %d\n", weather.wind);
}

int main() {
    srand(time(NULL));

    struct Weather currentWeather;
    initializeWeather(&currentWeather);
    printWeather(currentWeather);

    int numDays = 7;
    for (int i = 0; i < numDays; i++) {
        struct Weather forecast[numDays];
        for (int j = 0; j < numDays; j++) {
            initializeWeather(&forecast[j]);
            printf("Forecast for day %d:\n", i + j + 1);
            printWeather(forecast[j]);
        }
        printf("\n");
    }

    return 0;
}