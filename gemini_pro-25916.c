//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather types
#define SUNNY 1
#define CLOUDY 2
#define RAINY 3
#define STORMY 4

// Initialize the weather simulation
void init_weather(int *weather) {
    *weather = rand() % 4 + 1;
}

// Update the weather based on the current weather
void update_weather(int *weather) {
    int new_weather = rand() % 4 + 1;

    // If the weather is currently sunny, it will stay sunny or become cloudy
    if (*weather == SUNNY) {
        *weather = new_weather == SUNNY || new_weather == CLOUDY ? new_weather : *weather;
    }
    // If the weather is currently cloudy, it will stay cloudy or become sunny or rainy
    else if (*weather == CLOUDY) {
        *weather = new_weather == SUNNY || new_weather == CLOUDY || new_weather == RAINY ? new_weather : *weather;
    }
    // If the weather is currently rainy, it will stay rainy or become cloudy or stormy
    else if (*weather == RAINY) {
        *weather = new_weather == CLOUDY || new_weather == RAINY || new_weather == STORMY ? new_weather : *weather;
    }
    // If the weather is currently stormy, it will stay stormy or become rainy
    else if (*weather == STORMY) {
        *weather = new_weather == RAINY || new_weather == STORMY ? new_weather : *weather;
    }
}

// Print the current weather
void print_weather(int weather) {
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
        case STORMY:
            printf("The weather is stormy.\n");
            break;
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the weather
    int weather;
    init_weather(&weather);

    // Update the weather 10 times
    for (int i = 0; i < 10; i++) {
        update_weather(&weather);
        print_weather(weather);
    }

    return 0;
}