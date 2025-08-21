//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: happy
#include <stdio.h>
#include <unistd.h> // for sleep function
#include <stdlib.h> // for rand function

#define NUM_PLANETS 8
#define SUN "☀️"
#define PLANETS "🌍🌕🌑🪐🌌🛸⭐️🌙"
#define DISTANCE_MULTIPLIER 5

const char *planet_names[NUM_PLANETS] = {
    "Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"
};

void print_solar_system(int positions[]) {
    printf("\n\t🌌 The Wonderful Solar System 🌌\n");
    printf("\t==============================\n");
    
    // Print the sun
    printf("\t\t   %s\n", SUN);

    // Print planets in their positions
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("\t");
        for (int j = 0; j < positions[i]; j++) {
            printf("    "); // Padding based on position
        }
        printf("%s (%s)\n", PLANETS[i], planet_names[i]); // Planet symbol and name
    }
    printf("\t==============================\n");
}

void update_positions(int positions[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update each planet's position with some delightful randomness
        positions[i] = (positions[i] + (1 + rand() % DISTANCE_MULTIPLIER)) % 50; // Modulo to keep it in range
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    int positions[NUM_PLANETS] = {0}; // Initialize positions to zero

    printf("🌟 Welcome to the Solar System Simulation! 🌟\n");

    // Main simulation loop
    for (int year = 0; year < 10; year++) { // Simulate 10 years
        printf("\nYear %d:\n", year + 1);
        print_solar_system(positions);
        update_positions(positions);
        sleep(1); // Slow down for visibility
    }

    printf("\n🌈 Thank you for exploring the Solar System with us! 🌈\n");
    return 0;
}