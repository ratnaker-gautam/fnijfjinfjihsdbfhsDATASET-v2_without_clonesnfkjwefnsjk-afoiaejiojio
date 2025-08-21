//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
typedef enum {
    SUNNY,
    CLOUDY,
    RAINING,
    SNOWING
} weather_type;

// Define the weather transition probabilities
const float transition_probs[4][4] = {
    {0.8, 0.1, 0.05, 0.05},
    {0.2, 0.7, 0.05, 0.05},
    {0.1, 0.1, 0.8, 0.0},
    {0.0, 0.0, 0.1, 0.9}
};

// Generate a random weather type
weather_type generate_weather() {
    float r = (float)rand() / RAND_MAX;
    float cumulative_prob = 0.0;

    for (int i = 0; i < 4; i++) {
        cumulative_prob += transition_probs[0][i];
        if (r < cumulative_prob) {
            return i;
        }
    }

    return -1;  // Should never happen
}

// Print the weather type
void print_weather(weather_type weather) {
    switch (weather) {
        case SUNNY:
            printf("The weather is sunny.\n");
            break;
        case CLOUDY:
            printf("The weather is cloudy.\n");
            break;
        case RAINING:
            printf("The weather is raining.\n");
            break;
        case SNOWING:
            printf("The weather is snowing.\n");
            break;
    }
}

// Simulate the weather for a given number of days
void simulate_weather(int num_days) {
    // Initialize the weather to sunny
    weather_type weather = SUNNY;

    // Simulate the weather for each day
    for (int i = 0; i < num_days; i++) {
        // Generate a new weather type
        weather = generate_weather();

        // Print the weather type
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