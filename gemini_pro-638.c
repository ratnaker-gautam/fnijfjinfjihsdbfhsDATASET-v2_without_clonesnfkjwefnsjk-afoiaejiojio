//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather types
enum weather {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
};

// Weather transition probabilities
float transition_probabilities[4][4] = {
    {0.7, 0.2, 0.1, 0.0},  // SUNNY
    {0.3, 0.5, 0.2, 0.0},  // CLOUDY
    {0.1, 0.3, 0.5, 0.1},  // RAINY
    {0.0, 0.1, 0.3, 0.6}   // STORMY
};

// Generate a random weather type
enum weather generate_weather() {
    float r = (float) rand() / RAND_MAX;
    float cumulative_probability = 0.0;

    for (int i = 0; i < 4; i++) {
        cumulative_probability += transition_probabilities[0][i];
        if (r < cumulative_probability) {
            return i;
        }
    }

    return -1;  // Should never reach here
}

// Print the weather type
void print_weather(enum weather weather) {
    switch (weather) {
        case SUNNY:
            printf("Sunny");
            break;
        case CLOUDY:
            printf("Cloudy");
            break;
        case RAINY:
            printf("Rainy");
            break;
        case STORMY:
            printf("Stormy");
            break;
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate and print the initial weather
    enum weather current_weather = generate_weather();
    print_weather(current_weather);
    printf("\n");

    // Simulate the weather for 10 days
    for (int i = 0; i < 10; i++) {
        // Generate the next weather type
        current_weather = generate_weather();

        // Print the new weather
        print_weather(current_weather);
        printf("\n");
    }

    return 0;
}