//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Create arrays for the weather conditions
    int rain[7] = {0, 0, 0, 0, 0, 0, 0};
    int snow[7] = {0, 0, 0, 0, 0, 0, 0};
    int wind[7] = {0, 0, 0, 0, 0, 0, 0};
    int temp[7] = {0, 0, 0, 0, 0, 0, 0};

    // Simulate 7 days of weather
    for (int i = 0; i < 7; i++) {
        // Generate random weather conditions
        int rain_chance = rand() % 100;
        int snow_chance = rand() % 100;
        int wind_chance = rand() % 100;
        int temp_chance = rand() % 100;

        // Assign weather conditions based on probabilities
        if (rain_chance <= 50) {
            rain[i] = 1;
        }
        if (snow_chance <= 30) {
            snow[i] = 1;
        }
        if (wind_chance <= 70) {
            wind[i] = 1;
        }
        if (temp_chance <= 60) {
            temp[i] = 1;
        }

        // Print weather conditions for the day
        printf("Day %d: ", i + 1);
        if (rain[i]) {
            printf("Rainy ");
        }
        if (snow[i]) {
            printf("Snowy ");
        }
        if (wind[i]) {
            printf("Windy ");
        }
        if (temp[i]) {
            printf("Hot ");
        }
        printf("\n");
    }

    return 0;
}