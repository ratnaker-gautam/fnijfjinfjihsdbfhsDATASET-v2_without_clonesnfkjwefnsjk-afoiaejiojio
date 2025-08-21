//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define NUM_WEATHER_TYPES 5
#define NUM_COLORS 7

typedef struct {
    char name[20];
    float temperature;
    int rainChance;
    int windChance;
    int colorIndex;
} WeatherType;

WeatherType weatherTypes[NUM_WEATHER_TYPES] = {
    {"Melancholic Mists", -5.5, 60, 30, 0},
    {"Dreamy Drizzle", 1.5, 80, 50, 1},
    {"Whimsical Whirlwinds", 5.2, 10, 90, 2},
    {"Bizzare Blizzards", -10.3, 20, 95, 3},
    {"Fantastical Fog", 3.7, 40, 70, 4}
};

typedef struct {
    float r;
    float g;
    float b;
} Color;

Color colors[NUM_COLORS] = {
    {0.3, 0.5, 0.8},
    {0.8, 0.3, 0.5},
    {0.5, 0.3, 0.8},
    {0.8, 0.8, 0.3},
    {0.3, 0.8, 0.5},
    {0.5, 0.8, 0.3},
    {0.8, 0.5, 0.5}
};

int main() {
    srand(time(NULL));
    int i, j;

    WeatherType *currentWeather = weatherTypes;
    Color *currentColor = colors;

    printf("Welcome to the Surrealist Weather Simulator!\n");

    for (i = 0; i < 10; i++) {
        currentWeather = &weatherTypes[rand() % NUM_WEATHER_TYPES];
        currentColor = &colors[currentWeather->colorIndex];

        printf("\nToday we have %s weather.\n", currentWeather->name);
        printf("The temperature is %.2f degrees Celsius.\n", currentWeather->temperature);

        if (currentWeather->rainChance > rand() % 100) {
            printf("It's raining.\n");
        } else {
            printf("It's not raining.\n");
        }

        if (currentWeather->windChance > rand() % 100) {
            printf("The wind is blowing.\n");
        } else {
            printf("The wind is calm.\n");
        }

        printf("The sky is colored with %f, %f, %f.\n", currentColor->r, currentColor->g, currentColor->b);

        sleep(1);
    }

    printf("\nGoodbye! Come back tomorrow for another surreal adventure.");

    return 0;
}