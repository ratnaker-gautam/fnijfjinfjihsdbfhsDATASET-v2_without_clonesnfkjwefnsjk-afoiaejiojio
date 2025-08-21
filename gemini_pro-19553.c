//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather types
enum weather { SUNNY, CLOUDY, RAINY, STORMY };

// Get a random weather type
enum weather get_random_weather() {
    int r = rand() % 4;
    switch (r) {
        case 0:
            return SUNNY;
        case 1:
            return CLOUDY;
        case 2:
            return RAINY;
        case 3:
            return STORMY;
    }
    return -1; // This should never happen
}

// Print the weather type
void print_weather(enum weather weather) {
    switch (weather) {
        case SUNNY:
            printf("Sunny\n");
            break;
        case CLOUDY:
            printf("Cloudy\n");
            break;
        case RAINY:
            printf("Rainy\n");
            break;
        case STORMY:
            printf("Stormy\n");
            break;
    }
}

// Simulate the weather for a given number of days
void simulate_weather(int num_days) {
    for (int i = 0; i < num_days; i++) {
        enum weather weather = get_random_weather();
        print_weather(weather);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate the weather for 10 days
    simulate_weather(10);

    return 0;
}