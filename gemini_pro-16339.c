//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Ada Lovelace style weather simulation example program.

// Define the different weather conditions.
enum weather_condition {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
};

// Define the different weather intensities.
enum weather_intensity {
    LIGHT,
    MODERATE,
    HEAVY
};

// Define the structure of a weather event.
struct weather_event {
    enum weather_condition condition;
    enum weather_intensity intensity;
    int duration;
};

// Define the maximum number of weather events in a simulation.
#define MAX_WEATHER_EVENTS 100

// Generate a random weather event.
struct weather_event generate_random_weather_event() {
    // Generate a random weather condition.
    enum weather_condition condition = rand() % 4;

    // Generate a random weather intensity.
    enum weather_intensity intensity = rand() % 3;

    // Generate a random duration for the weather event.
    int duration = rand() % 10 + 1;

    // Return the generated weather event.
    return (struct weather_event) {condition, intensity, duration};
}

// Simulate the weather for a given number of days.
void simulate_weather(int num_days) {
    // Create an array to store the weather events for each day.
    struct weather_event weather_events[num_days];

    // Generate a random weather event for each day.
    for (int i = 0; i < num_days; i++) {
        weather_events[i] = generate_random_weather_event();
    }

    // Print the weather forecast for each day.
    for (int i = 0; i < num_days; i++) {
        printf("Day %d: ", i + 1);

        // Print the weather condition.
        switch (weather_events[i].condition) {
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

        // Print the weather intensity.
        switch (weather_events[i].intensity) {
            case LIGHT:
                printf(" (light)");
                break;
            case MODERATE:
                printf(" (moderate)");
                break;
            case HEAVY:
                printf(" (heavy)");
                break;
        }

        // Print the duration of the weather event.
        printf(" for %d hours.\n", weather_events[i].duration);
    }
}

// Main function.
int main() {
    // Seed the random number generator.
    srand(time(NULL));

    // Simulate the weather for 10 days.
    simulate_weather(10);

    return 0;
}