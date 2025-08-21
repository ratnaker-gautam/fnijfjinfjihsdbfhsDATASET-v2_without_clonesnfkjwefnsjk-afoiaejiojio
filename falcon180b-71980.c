//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2

// Function to print weather condition
void printWeather(int weather) {
    switch (weather) {
        case SUNNY:
            printf("The weather is sunny.\n");
            break;
        case CLOUDY:
            printf("The weather is cloudy.\n");
            break;
        case RAINY:
            printf("The weather is rainy.\n");
            break;
        default:
            printf("Invalid weather condition.\n");
            break;
    }
}

// Function to simulate weather for a day
void simulateDay(int *weather, int *chanceOfRain) {
    // Randomly change weather condition
    int randNum = rand() % 3;
    *weather = randNum;

    // Calculate chance of rain based on current weather condition
    if (*weather == SUNNY || *weather == CLOUDY) {
        *chanceOfRain = rand() % 2;
    } else {
        *chanceOfRain = 1;
    }

    // Print weather condition for the day
    printWeather(*weather);
}

// Function to simulate weather for a week
void simulateWeek(int *weather, int *chanceOfRain) {
    for (int i = 0; i < 7; i++) {
        simulateDay(weather, chanceOfRain);
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed random number generator with current time

    int weather = SUNNY;
    int chanceOfRain = 0;

    simulateWeek(&weather, &chanceOfRain);

    return 0;
}