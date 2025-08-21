//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
enum weather_type {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
};

// Define the weather probabilities
int weather_probabilities[] = {
    50, // SUNNY
    30, // CLOUDY
    15, // RAINY
    5  // STORMY
};

// Get a random weather type
enum weather_type get_random_weather() {
    int sum = 0;
    for (int i = 0; i < 4; i++) {
        sum += weather_probabilities[i];
    }

    int random_number = rand() % sum;

    for (int i = 0; i < 4; i++) {
        if (random_number < weather_probabilities[i]) {
            return i;
        }

        random_number -= weather_probabilities[i];
    }

    return -1; // This should never happen
}

// Print the weather forecast
void print_weather_forecast(enum weather_type weather) {
    switch (weather) {
        case SUNNY:
            printf("The weather will be sunny today.");
            break;
        case CLOUDY:
            printf("The weather will be cloudy today.");
            break;
        case RAINY:
            printf("The weather will be rainy today.");
            break;
        case STORMY:
            printf("The weather will be stormy today.");
            break;
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Get a random weather type
    enum weather_type weather = get_random_weather();

    // Print the weather forecast
    print_weather_forecast(weather);

    return 0;
}