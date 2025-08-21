//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Transition probabilities
#define P_SUNNY_TO_CLOUDY 0.2
#define P_SUNNY_TO_RAINY 0.1
#define P_SUNNY_TO_STORMY 0.05
#define P_CLOUDY_TO_SUNNY 0.3
#define P_CLOUDY_TO_RAINY 0.4
#define P_CLOUDY_TO_STORMY 0.1
#define P_RAINY_TO_SUNNY 0.1
#define P_RAINY_TO_CLOUDY 0.3
#define P_RAINY_TO_STORMY 0.2
#define P_STORMY_TO_SUNNY 0.05
#define P_STORMY_TO_CLOUDY 0.2
#define P_STORMY_TO_RAINY 0.3

// Initialize the weather
int weather = SUNNY;

// Simulate the weather for a given number of days
void simulate_weather(int days) {
    for (int i = 0; i < days; i++) {
        // Get a random number to determine the next weather condition
        double r = (double)rand() / RAND_MAX;

        // Update the weather based on the transition probabilities
        if (weather == SUNNY) {
            if (r < P_SUNNY_TO_CLOUDY) {
                weather = CLOUDY;
            } else if (r < P_SUNNY_TO_RAINY) {
                weather = RAINY;
            } else if (r < P_SUNNY_TO_STORMY) {
                weather = STORMY;
            }
        } else if (weather == CLOUDY) {
            if (r < P_CLOUDY_TO_SUNNY) {
                weather = SUNNY;
            } else if (r < P_CLOUDY_TO_RAINY) {
                weather = RAINY;
            } else if (r < P_CLOUDY_TO_STORMY) {
                weather = STORMY;
            }
        } else if (weather == RAINY) {
            if (r < P_RAINY_TO_SUNNY) {
                weather = SUNNY;
            } else if (r < P_RAINY_TO_CLOUDY) {
                weather = CLOUDY;
            } else if (r < P_RAINY_TO_STORMY) {
                weather = STORMY;
            }
        } else if (weather == STORMY) {
            if (r < P_STORMY_TO_SUNNY) {
                weather = SUNNY;
            } else if (r < P_STORMY_TO_CLOUDY) {
                weather = CLOUDY;
            } else if (r < P_STORMY_TO_RAINY) {
                weather = RAINY;
            }
        }

        // Print the weather for the day
        switch (weather) {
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

    // Simulate the weather for 30 days
    simulate_weather(30);

    return 0;
}