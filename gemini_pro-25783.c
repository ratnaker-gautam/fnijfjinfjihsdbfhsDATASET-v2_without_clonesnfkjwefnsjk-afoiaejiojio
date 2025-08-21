//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_LOCATIONS 5
#define NUM_DAYS 30

// Weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
} weather_condition;

// Location struct
typedef struct {
    char *name;
    weather_condition weather;
} location;

// Global variables
location locations[NUM_LOCATIONS] = {
    {"London", SUNNY},
    {"Paris", CLOUDY},
    {"Rome", RAINY},
    {"Berlin", STORMY},
    {"Madrid", SUNNY}
};

// Function prototypes
void print_weather(location *loc);
void update_weather(location *loc);

// Main function
int main() {
    // Seed random number generator
    srand(time(NULL));

    // Print initial weather conditions
    for (int i = 0; i < NUM_LOCATIONS; i++) {
        print_weather(&locations[i]);
    }

    // Update weather conditions for each day
    for (int day = 1; day <= NUM_DAYS; day++) {
        printf("Day %d:\n", day);
        for (int i = 0; i < NUM_LOCATIONS; i++) {
            update_weather(&locations[i]);
            print_weather(&locations[i]);
        }
        printf("\n");
    }

    return 0;
}

// Function to print weather conditions
void print_weather(location *loc) {
    printf("%s: ", loc->name);
    switch (loc->weather) {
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
    printf("\n");
}

// Function to update weather conditions
void update_weather(location *loc) {
    // Get random number between 0 and 3
    int r = rand() % 4;

    // Update weather condition
    loc->weather = r;
}