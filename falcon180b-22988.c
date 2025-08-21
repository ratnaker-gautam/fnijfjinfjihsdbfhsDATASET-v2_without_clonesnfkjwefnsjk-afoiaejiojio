//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define NUM_WEATHERS 7
#define NUM_DAYS 30

struct City {
    char name[20];
    int temperature;
    int humidity;
    int precipitation;
};

struct Weather {
    char name[20];
    int temperature;
    int humidity;
    int precipitation;
};

int main() {
    srand(time(NULL));

    struct City cities[NUM_CITIES];
    struct Weather weathers[NUM_WEATHERS];

    for (int i = 0; i < NUM_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].temperature = rand() % 41 - 20;
        cities[i].humidity = rand() % 81;
        cities[i].precipitation = rand() % 101;
    }

    for (int i = 0; i < NUM_WEATHERS; i++) {
        sprintf(weathers[i].name, "Weather %d", i + 1);
        weathers[i].temperature = rand() % 41 - 20;
        weathers[i].humidity = rand() % 81;
        weathers[i].precipitation = rand() % 101;
    }

    int current_weather = 0;

    for (int day = 1; day <= NUM_DAYS; day++) {
        printf("Day %d\n", day);

        for (int i = 0; i < NUM_CITIES; i++) {
            printf("City %s: ", cities[i].name);

            if (current_weather == 0) {
                printf("Sunny\n");
            } else if (current_weather == 1) {
                printf("Cloudy\n");
            } else if (current_weather == 2) {
                printf("Rainy\n");
            } else if (current_weather == 3) {
                printf("Thunderstorm\n");
            } else if (current_weather == 4) {
                printf("Snowy\n");
            } else if (current_weather == 5) {
                printf("Hazy\n");
            } else {
                printf("Stormy\n");
            }
        }

        printf("\n");

        current_weather = (current_weather + 1) % NUM_WEATHERS;
    }

    return 0;
}