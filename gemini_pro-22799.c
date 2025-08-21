//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather types
enum weather_type {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
};

// Create a random weather generator
int get_random_weather() {
    return rand() % 4;
}

// Print the weather forecast for the next 7 days
void print_weather_forecast() {
    int weather_types[7];

    // Generate a random weather forecast for the next 7 days
    for (int i = 0; i < 7; i++) {
        weather_types[i] = get_random_weather();
    }

    // Print the weather forecast
    printf("Weather Forecast for the Next 7 Days:\n");
    for (int i = 0; i < 7; i++) {
        switch (weather_types[i]) {
            case SUNNY:
                printf("Day %d: Sunny\n", i + 1);
                break;
            case CLOUDY:
                printf("Day %d: Cloudy\n", i + 1);
                break;
            case RAINY:
                printf("Day %d: Rainy\n", i + 1);
                break;
            case STORMY:
                printf("Day %d: Stormy\n", i + 1);
                break;
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Print the weather forecast
    print_weather_forecast();

    return 0;
}