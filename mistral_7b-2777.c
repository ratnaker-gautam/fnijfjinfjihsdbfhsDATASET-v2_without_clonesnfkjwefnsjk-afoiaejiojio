//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: inquisitive
// WeatherSimulator.c
// An inquisitive weather simulation program using random numbers

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30
#define LOWEST_TEMP -20
#define HIGHEST_TEMP 40
#define RAIN_CHANCE 0.3

struct Day {
    int day;
    int temperature;
    int rain;
};

void printDay(struct Day day) {
    char *rainText;

    if (day.rain) {
        rainText = "rainy";
    } else {
        rainText = "sunny";
    }

    printf("\nDay %d:\n", day.day);
    printf("Temperature: %d°C\n", day.temperature);
    printf("Weather: %s\n", rainText);
}

int generateRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void simulateDay(struct Day *day) {
    day->temperature = generateRandomNumber(LOWEST_TEMP, HIGHEST_TEMP);
    day->rain = (generateRandomNumber(0, 100) < RAIN_CHANCE * 100);
}

int main() {
    srand(time(NULL)); // seed random number generator

    struct Day days[NUM_DAYS];

    printf("Weather Simulation:\n\n");

    for (int i = 0; i < NUM_DAYS; ++i) {
        simulateDay(&days[i]);
        printDay(days[i]);
    }

    return 0;
}