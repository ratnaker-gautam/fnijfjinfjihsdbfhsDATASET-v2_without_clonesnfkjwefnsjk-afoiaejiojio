//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
} weather_condition_t;

// Define the weather simulation parameters
#define NUM_DAYS 30
#define NUM_SIMULATIONS 1000

// Function to generate a random weather condition
weather_condition_t generate_weather_condition() {
    int random_number = rand() % 4;
    switch (random_number) {
        case 0:
            return SUNNY;
        case 1:
            return CLOUDY;
        case 2:
            return RAINY;
        case 3:
            return STORMY;
        default:
            return SUNNY;
    }
}

// Function to simulate the weather for a given number of days
void simulate_weather(int num_days) {
    // Initialize the weather conditions array
    weather_condition_t weather_conditions[num_days];

    // Generate the weather conditions for each day
    for (int i = 0; i < num_days; i++) {
        weather_conditions[i] = generate_weather_condition();
    }

    // Print the weather conditions for each day
    for (int i = 0; i < num_days; i++) {
        switch (weather_conditions[i]) {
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

// Function to run the weather simulation multiple times
void run_weather_simulation(int num_simulations, int num_days) {
    // Initialize the weather conditions array
    weather_condition_t weather_conditions[num_simulations][num_days];

    // Generate the weather conditions for each simulation and day
    for (int i = 0; i < num_simulations; i++) {
        for (int j = 0; j < num_days; j++) {
            weather_conditions[i][j] = generate_weather_condition();
        }
    }

    // Print the weather conditions for each simulation and day
    for (int i = 0; i < num_simulations; i++) {
        printf("Simulation %d:\n", i + 1);
        for (int j = 0; j < num_days; j++) {
            switch (weather_conditions[i][j]) {
                case SUNNY:
                    printf("Day %d: Sunny\n", j + 1);
                    break;
                case CLOUDY:
                    printf("Day %d: Cloudy\n", j + 1);
                    break;
                case RAINY:
                    printf("Day %d: Rainy\n", j + 1);
                    break;
                case STORMY:
                    printf("Day %d: Stormy\n", j + 1);
                    break;
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate the weather for 30 days
    simulate_weather(30);

    // Run the weather simulation 1000 times
    run_weather_simulation(1000, 30);

    return 0;
}