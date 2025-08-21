//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY
} weather_condition;

// Define the weather simulation parameters
struct weather_params {
    int sunny_prob;
    int cloudy_prob;
    int rainy_prob;
    int snowy_prob;
};

// Initialize the weather simulation parameters
struct weather_params params = {
    .sunny_prob = 50,
    .cloudy_prob = 30,
    .rainy_prob = 15,
    .snowy_prob = 5
};

// Get a random weather condition
weather_condition get_random_weather() {
    int r = rand() % 100;
    if (r < params.sunny_prob) {
        return SUNNY;
    } else if (r < params.sunny_prob + params.cloudy_prob) {
        return CLOUDY;
    } else if (r < params.sunny_prob + params.cloudy_prob + params.rainy_prob) {
        return RAINY;
    } else {
        return SNOWY;
    }
}

// Simulate the weather for a given number of days
void simulate_weather(int num_days) {
    for (int i = 0; i < num_days; i++) {
        weather_condition weather = get_random_weather();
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
            case SNOWY:
                printf("Day %d: Snowy\n", i + 1);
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