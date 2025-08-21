//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RAIN_CHANCE 30
#define SNOW_CHANCE 10

typedef enum {
    CLEAR,
    RAIN,
    SNOW
} WeatherCondition;

// Function to generate a random integer between min and max
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random weather condition
WeatherCondition get_weather() {
    int chance = rand_int(0, 100);
    if (chance < RAIN_CHANCE) {
        return RAIN;
    } else if (chance < RAIN_CHANCE + SNOW_CHANCE) {
        return SNOW;
    } else {
        return CLEAR;
    }
}

// Function to print the weather condition in a cyberpunk style
void print_weather(WeatherCondition weather) {
    switch (weather) {
        case CLEAR:
            printf("The neon lights of the city pierce the darkness, casting an ethereal glow on the concrete jungle below.\n");
            break;
        case RAIN:
            printf("A relentless downpour hammers the streets, creating a symphony of neon reflections. The air is thick with the scent of wet asphalt and ozone.\n");
            break;
        case SNOW:
            printf("Flurries of synthetic snow dance through the air, illuminating the city in a kaleidoscope of colors. The cold wind howls like a banshee, carrying the sound of distant sirens.\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    // Generate and print the weather condition
    WeatherCondition weather = get_weather();
    print_weather(weather);

    return 0;
}