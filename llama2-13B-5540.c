//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define MAX_CITIES 10

typedef struct city {
    char name[50];
    int temperature;
    int humidity;
} city;

city cities[MAX_CITIES] = {
    {"New York", 22, 60},
    {"Los Angeles", 28, 40},
    {"Chicago", 20, 70},
    {"Houston", 25, 80},
    {"Phoenix", 35, 10},
    {"Philadelphia", 20, 60},
    {"San Antonio", 22, 70},
    {"San Diego", 25, 60},
    {"Dallas", 22, 80},
    {"San Jose", 20, 70}
};

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CITIES; i++) {
        printf("Weather forecast for %s: ", cities[i].name);

        int weather_type = rand() % WEATHER_TYPES;

        switch (weather_type) {
            case 0:
                printf("Sunny with a high of %d degrees\n", cities[i].temperature + (rand() % 10));
                break;
            case 1:
                printf("Partly cloudy with a high of %d degrees\n", cities[i].temperature + (rand() % 10));
                break;
            case 2:
                printf("Rainy with a high of %d degrees\n", cities[i].temperature + (rand() % 10));
                break;
            case 3:
                printf("Snowy with a high of %d degrees\n", cities[i].temperature + (rand() % 10));
                break;
            case 4:
                printf("Windy with a high of %d degrees\n", cities[i].temperature + (rand() % 10));
                break;
        }
    }

    return 0;
}