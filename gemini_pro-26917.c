//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
enum weather {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
};

// Define the probability of each weather condition
const int probabilities[] = {
    40,  // SUNNY
    30,  // CLOUDY
    20,  // RAINY
    10   // STORMY
};

// Generate a random weather condition
enum weather generate_weather() {
    int random_number = rand() % 100;
    int cumulative_probability = 0;

    for (int i = 0; i < 4; i++) {
        cumulative_probability += probabilities[i];
        if (random_number < cumulative_probability) {
            return i;
        }
    }

    // Should never reach here
    return -1;
}

// Simulate the weather for a given number of days
void simulate_weather(int num_days) {
    for (int i = 0; i < num_days; i++) {
        enum weather weather = generate_weather();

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
            default:
                printf("Error: Invalid weather condition\n");
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Simulate the weather for 10 days
    simulate_weather(10);

    return 0;
}