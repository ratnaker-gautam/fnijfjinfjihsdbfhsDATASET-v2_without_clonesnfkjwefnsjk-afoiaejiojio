//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate random weather conditions
void generateWeather() {
    int weatherType = rand() % 4;
    switch(weatherType) {
        case 0:
            printf("It's a sunny day!\n");
            break;
        case 1:
            printf("It's a rainy day.\n");
            break;
        case 2:
            printf("There's a thunderstorm.\n");
            break;
        case 3:
            printf("It's snowing.\n");
            break;
        default:
            printf("Invalid weather condition.\n");
            break;
    }
}

// Function to display the current weather conditions
void displayWeather() {
    int weatherType = rand() % 4;
    switch(weatherType) {
        case 0:
            printf("The sun is shining brightly.\n");
            break;
        case 1:
            printf("The rain is pouring down.\n");
            break;
        case 2:
            printf("The thunder is rumbling in the distance.\n");
            break;
        case 3:
            printf("The snow is falling gently.\n");
            break;
        default:
            printf("Invalid weather condition.\n");
            break;
    }
}

// Function to simulate a day's weather
void simulateWeather() {
    int hours = 24;
    for(int i = 0; i < hours; i++) {
        generateWeather();
        displayWeather();
        sleep(3600); // Sleep for one hour
    }
}

int main() {
    printf("Welcome to the Weather Simulation!\n");
    printf("Press any key to start the simulation.\n");
    getchar();
    simulateWeather();
    return 0;
}