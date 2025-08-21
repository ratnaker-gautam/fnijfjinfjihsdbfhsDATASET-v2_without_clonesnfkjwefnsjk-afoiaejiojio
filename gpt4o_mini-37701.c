//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define constants for the solar system
#define NUM_PLANETS 8

// Structure to store planet information
typedef struct {
    char name[10];
    float distance_from_sun; // in million kilometers
    float size;              // in km
    float orbit_speed;       // in degrees per day
} Planet;

// Function to initialize planets
void initialize_planets(Planet planets[]) {
    snprintf(planets[0].name, 10, "Mercury");
    planets[0].distance_from_sun = 57.91;
    planets[0].size = 4879;
    planets[0].orbit_speed = 4.74;

    snprintf(planets[1].name, 10, "Venus");
    planets[1].distance_from_sun = 108.2;
    planets[1].size = 12104;
    planets[1].orbit_speed = 1.97;

    snprintf(planets[2].name, 10, "Earth");
    planets[2].distance_from_sun = 149.6;
    planets[2].size = 12742;
    planets[2].orbit_speed = 1.0;

    snprintf(planets[3].name, 10, "Mars");
    planets[3].distance_from_sun = 227.9;
    planets[3].size = 6779;
    planets[3].orbit_speed = 0.53;

    snprintf(planets[4].name, 10, "Jupiter");
    planets[4].distance_from_sun = 778.3;
    planets[4].size = 139820;
    planets[4].orbit_speed = 0.083;

    snprintf(planets[5].name, 10, "Saturn");
    planets[5].distance_from_sun = 1427;
    planets[5].size = 116460;
    planets[5].orbit_speed = 0.034;

    snprintf(planets[6].name, 10, "Uranus");
    planets[6].distance_from_sun = 2871;
    planets[6].size = 50724;
    planets[6].orbit_speed = 0.012;

    snprintf(planets[7].name, 10, "Neptune");
    planets[7].distance_from_sun = 4497;
    planets[7].size = 49244;
    planets[7].orbit_speed = 0.006;
}

// Function to print the solar system status
void print_solar_system(Planet planets[], float angles[]) {
    printf("\n🌌 Welcome to the Solar System! 🌌\n\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf("Distance from Sun: %.2f million km\n", planets[i].distance_from_sun);
        printf("Size: %.2f km\n", planets[i].size);
        printf("Orbit Angle: %.2f°\n", angles[i]);
        printf("\n");
    }
    printf("✨ Enjoy the cosmic view! ✨\n");
}

// Function to simulate orbits
void simulate_orbits(Planet planets[]) {
    float angles[NUM_PLANETS] = { 0.0 };
    for (int day = 0; day < 360; day++) {
        printf("\033[H\033[J"); // Clear console (Linux terminal)
        print_solar_system(planets, angles);
        
        // Update angles for each planet
        for (int i = 0; i < NUM_PLANETS; i++) {
            angles[i] += planets[i].orbit_speed;
            if (angles[i] >= 360) {
                angles[i] -= 360;
            }
        }
        sleep(1); // Wait for a second before the next iteration
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    simulate_orbits(planets);
    
    return 0;
}