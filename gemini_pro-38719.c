//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define some funny weather conditions
#define WEATHER_SUNNY "It's a beautiful day in the neighborhood!"
#define WEATHER_RAINY "It's raining cats and dogs!"
#define WEATHER_SNOWY "It's snowing like crazy!"
#define WEATHER_WINDY "The wind is howling like a banshee!"
#define WEATHER_FOGGY "It's so foggy, I can't see my hand in front of my face!"
#define WEATHER_HAILING "It's hailing like crazy!"
#define WEATHER_THUNDERING "It's thundering and lightning!"
#define WEATHER_TORNADOING "There's a tornado coming! Run for your lives!"

// Define the main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Get a random weather condition
    int weatherCondition = rand() % 8;

    // Print the weather condition
    switch (weatherCondition) {
        case 0:
            printf("%s\n", WEATHER_SUNNY);
            break;
        case 1:
            printf("%s\n", WEATHER_RAINY);
            break;
        case 2:
            printf("%s\n", WEATHER_SNOWY);
            break;
        case 3:
            printf("%s\n", WEATHER_WINDY);
            break;
        case 4:
            printf("%s\n", WEATHER_FOGGY);
            break;
        case 5:
            printf("%s\n", WEATHER_HAILING);
            break;
        case 6:
            printf("%s\n", WEATHER_THUNDERING);
            break;
        case 7:
            printf("%s\n", WEATHER_TORNADOING);
            break;
    }

    // Return 0 to indicate success
    return 0;
}