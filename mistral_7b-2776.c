//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define some funny weather conditions
typedef enum {
    SUNNY = 0,
    CLOUDS = 1,
    RAINY = 2,
    SNOWY = 3,
    SLIMEY = 4,
    WINDY = 5,
    RAINBOWY = 6,
    FOGGY = 7
} WeatherCondition;

// Generate a random weather condition
WeatherCondition generateRandomWeather() {
    int roll = rand() % 8;
    switch (roll) {
        case 0:
            return SUNNY;
        case 1:
            return CLOUDS;
        case 2:
            return RAINY;
        case 3:
            return SNOWY;
        case 4:
            return SLIMEY;
        case 5:
            return WINDY;
        case 6:
            return RAINBOWY;
        case 7:
            return FOGGY;
    }
    return SUNNY; // In case of an error
}

// Print a funny message for each weather condition
void printWeatherMessage(WeatherCondition condition) {
    switch (condition) {
        case SUNNY:
            printf("The sun is smiling at you! Isn't that nice?\n");
            break;
        case CLOUDS:
            printf("The clouds are whispering secrets to each other. Shhh...\n");
            break;
        case RAINY:
            printf("It's raining cats and dogs! Better take an umbrella!\n");
            break;
        case SNOWY:
            printf("It's snowing outside! Let's make a snowman!\n");
            break;
        case SLIMEY:
            printf("Ewww! It's raining slime today! Gross!\n");
            break;
        case WINDY:
            printf("The wind is so strong, it's blowing my socks off!\n");
            break;
        case RAINBOWY:
            printf("Look! A rainbow! Let's follow it to the end of the world!\n");
            break;
        case FOGGY:
            printf("It's so foggy outside, I can't even see my own nose!\n");
            break;
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Welcome to the Funny Weather Simulation program!\n");

    int daysInWeek = 7; // Simulate the weather for one week

    for (int day = 1; day <= daysInWeek; day++) {
        WeatherCondition weather = generateRandomWeather();
        printWeatherMessage(weather);
    }

    printf("The end.\n");

    return EXIT_SUCCESS;
}