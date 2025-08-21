//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
enum weather_condition {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
};

// Define the probability of each weather condition
const double weather_probs[] = {0.6, 0.3, 0.1, 0.0};

// Get a random weather condition
enum weather_condition get_random_weather() {
    double rand_num = (double)rand() / (double)RAND_MAX;
    
    //weather_probs: 0-0.6 / 0.6-0.9 / 0.9-1.0
    //index         :  0    /   1     /   2
    for (int i = 0; i < 3; i++) {
        if (rand_num < weather_probs[i]) {
            return i;
        }
    }
    
    // If we reach here, then rand_num must be >= 1.0, which should never happen
    return -1;
}

// Print the weather condition
void print_weather(enum weather_condition weather) {
    switch (weather) {
        case SUNNY:
            printf("The weather is sunny.\n");
            break;
        case CLOUDY:
            printf("The weather is cloudy.\n");
            break;
        case RAINY:
            printf("The weather is rainy.\n");
            break;
        case STORMY:
            printf("The weather is stormy.\n");
            break;
        default:
            printf("Invalid weather condition.\n");
    }
}

// Simulate the weather
void simulate_weather(int num_days) {
    // Seed the random number generator
    srand(time(NULL));
    
    // Simulate the weather for each day
    for (int i = 0; i < num_days; i++) {
        enum weather_condition weather = get_random_weather();
        print_weather(weather);
    }
}

int main() {
    // Simulate the weather for 10 days
    simulate_weather(10);
    
    return 0;
}