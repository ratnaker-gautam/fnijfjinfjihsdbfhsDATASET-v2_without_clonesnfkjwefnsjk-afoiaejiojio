//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLANETS 8
#define DAYS_PER_YEAR 365
#define HOURS_PER_DAY 24
#define MINUTES_PER_HOUR 60
#define SECONDS_PER_MINUTE 60

// Define the planets in the solar system
typedef struct {
    char name[20];
    int distance_from_sun;
    int orbit_time;
} Planet;

// Initialize the planets
Planet planets[NUM_PLANETS] = {
    {"Mercury", 57, 88},
    {"Venus", 108, 225},
    {"Earth", 149, 365},
    {"Mars", 227, 687},
    {"Jupiter", 778, 4332},
    {"Saturn", 1427, 10759},
    {"Uranus", 2871, 30685},
    {"Neptune", 4498, 60182}
};

// Simulate one day in the solar system
void simulate_day(int current_planet) {
    // Calculate the percentage of the planet's orbit completed
    double percentage_completed = ((double)current_planet / planets[current_planet].orbit_time) * 100;

    // Calculate the distance traveled by the planet in one day
    int distance_traveled = (int)((double)planets[current_planet].distance_from_sun / planets[current_planet].orbit_time) * (100 - percentage_completed);

    // Print the current status of the planet
    printf("Day %d: %s is %.2f%% through its orbit and has traveled %d million kilometers.\n", current_planet + 1, planets[current_planet].name, percentage_completed, distance_traveled);
}

// Simulate one year in the solar system
void simulate_year() {
    int current_planet = 0;
    int days_passed = 0;

    // Loop through each planet and simulate one day at a time
    while (days_passed < DAYS_PER_YEAR) {
        simulate_day(current_planet);
        days_passed++;

        // Move on to the next planet
        current_planet = (current_planet + 1) % NUM_PLANETS;
    }
}

int main() {
    srand(time(NULL));

    // Simulate one year in the solar system
    simulate_year();

    return 0;
}