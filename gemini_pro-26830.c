//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: configurable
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
typedef struct {
    int num_days;             // Number of days to simulate
    double prob_sunny;        // Probability of sunny weather
    double prob_cloudy;       // Probability of cloudy weather
    double prob_rainy;        // Probability of rainy weather
    double prob_snowy;        // Probability of snowy weather
} weather_params;

// Generate a random weather condition
weather_condition generate_weather(weather_params params) {
    double r = (double)rand() / RAND_MAX;

    if (r < params.prob_sunny) {
        return SUNNY;
    } else if (r < params.prob_sunny + params.prob_cloudy) {
        return CLOUDY;
    } else if (r < params.prob_sunny + params.prob_cloudy + params.prob_rainy) {
        return RAINY;
    } else {
        return SNOWY;
    }
}

// Simulate the weather for a given number of days
void simulate_weather(weather_params params) {
    // Initialize the random number generator
    srand(time(NULL));

    // Simulate the weather for each day
    for (int i = 0; i < params.num_days; i++) {
        weather_condition weather = generate_weather(params);

        // Print the weather condition for the day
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

// Main function
int main() {
    // Define the weather simulation parameters
    weather_params params = {
        .num_days = 30,
        .prob_sunny = 0.5,
        .prob_cloudy = 0.3,
        .prob_rainy = 0.15,
        .prob_snowy = 0.05
    };

    // Simulate the weather
    simulate_weather(params);

    return 0;
}