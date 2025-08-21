//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_CITIES 5
#define NUM_WEATHERS 7
#define NUM_DAYS 30

typedef struct {
    char name[20];
    int x;
    int y;
} City;

typedef struct {
    char name[20];
    int min_temp;
    int max_temp;
    int humidity;
} Weather;

City cities[NUM_CITIES] = {
    {"City 1", 0, 0},
    {"City 2", 100, 0},
    {"City 3", 200, 0},
    {"City 4", 300, 0},
    {"City 5", 400, 0}
};

Weather weathers[NUM_WEATHERS] = {
    {"Sunny", 20, 30, 50},
    {"Rainy", 10, 20, 80},
    {"Cloudy", 15, 25, 60},
    {"Stormy", 5, 15, 90},
    {"Snowy", -5, 5, 70},
    {"Hazy", 18, 28, 40},
    {"Foggy", 12, 22, 80}
};

int main() {
    srand(time(NULL));

    int weather_index = rand() % NUM_WEATHERS;
    weathers[weather_index].name[0] = toupper(weathers[weather_index].name[0]);
    printf("The weather for the next 30 days will be %s.\n", weathers[weather_index].name);

    for (int i = 0; i < NUM_CITIES; i++) {
        int x = rand() % 500 - 250;
        int y = rand() % 500 - 250;
        cities[i].x = x;
        cities[i].y = y;
        printf("City %d: %s (%d, %d)\n", i + 1, cities[i].name, x, y);
    }

    for (int day = 1; day <= NUM_DAYS; day++) {
        for (int i = 0; i < NUM_CITIES; i++) {
            int temp = weathers[weather_index].min_temp + rand() % (weathers[weather_index].max_temp - weathers[weather_index].min_temp + 1);
            printf("Day %d - City %d: %s, Temperature: %d°C, Humidity: %d%%\n", day, i + 1, weathers[weather_index].name, temp, weathers[weather_index].humidity);
        }
    }

    return 0;
}