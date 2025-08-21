//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define NUM_CELESTIAL_BODIES 8
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    double distance_from_sun;  // in millions of km
    double diameter;            // in km
    double orbital_period;      // in Earth days
    double rotation_period;     // in Earth hours
    char type[MAX_NAME_LENGTH]; // "planet", "dwarf planet", "moon", etc.
} CelestialBody;

void initialize_solar_system(CelestialBody bodies[]) {
    // Initialize the solar system with the planets
    strcpy(bodies[0].name, "Mercury");
    bodies[0].distance_from_sun = 57.91;
    bodies[0].diameter = 4879;
    bodies[0].orbital_period = 88;
    bodies[0].rotation_period = 1407.6;
    strcpy(bodies[0].type, "planet");

    strcpy(bodies[1].name, "Venus");
    bodies[1].distance_from_sun = 108.2;
    bodies[1].diameter = 12104;
    bodies[1].orbital_period = 225;
    bodies[1].rotation_period = 5832.5;
    strcpy(bodies[1].type, "planet");

    strcpy(bodies[2].name, "Earth");
    bodies[2].distance_from_sun = 149.6;
    bodies[2].diameter = 12742;
    bodies[2].orbital_period = 365.25;
    bodies[2].rotation_period = 24;
    strcpy(bodies[2].type, "planet");

    strcpy(bodies[3].name, "Mars");
    bodies[3].distance_from_sun = 227.9;
    bodies[3].diameter = 6779;
    bodies[3].orbital_period = 687;
    bodies[3].rotation_period = 24.6;
    strcpy(bodies[3].type, "planet");

    strcpy(bodies[4].name, "Jupiter");
    bodies[4].distance_from_sun = 778.5;
    bodies[4].diameter = 139820;
    bodies[4].orbital_period = 4331;
    bodies[4].rotation_period = 9.93;
    strcpy(bodies[4].type, "planet");

    strcpy(bodies[5].name, "Saturn");
    bodies[5].distance_from_sun = 1427;
    bodies[5].diameter = 116460;
    bodies[5].orbital_period = 10747;
    bodies[5].rotation_period = 10.7;
    strcpy(bodies[5].type, "planet");

    strcpy(bodies[6].name, "Uranus");
    bodies[6].distance_from_sun = 2871;
    bodies[6].diameter = 50724;
    bodies[6].orbital_period = 30589;
    bodies[6].rotation_period = 17.2;
    strcpy(bodies[6].type, "planet");

    strcpy(bodies[7].name, "Neptune");
    bodies[7].distance_from_sun = 4497.1;
    bodies[7].diameter = 49244;
    bodies[7].orbital_period = 59800;
    bodies[7].rotation_period = 16.1;
    strcpy(bodies[7].type, "planet");
}

void print_solar_system_info(CelestialBody bodies[]) {
    printf("Welcome to the Solar System Simulation!\n");
    printf("---------------------------------------------------------\n");
    printf("| %-10s | %-12s | %-10s | %-15s | %-15s |\n", "Name", "Distance (M km)", "Diameter (km)", "Orbital Period (days)", "Rotation Period (h)");
    printf("---------------------------------------------------------\n");
    
    for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
        printf("| %-10s | %-12.2f | %-10.2f | %-15.2f | %-15.2f |\n", 
               bodies[i].name, 
               bodies[i].distance_from_sun, 
               bodies[i].diameter, 
               bodies[i].orbital_period, 
               bodies[i].rotation_period);
    }
    printf("---------------------------------------------------------\n");
}

void simulate_orbits(CelestialBody bodies[]) {
    printf("Simulating orbits...\n");
    for (int day = 0; day < 10; day++) {
        printf("Day %d:\n", day + 1);
        
        for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
            double angle = (day / bodies[i].orbital_period) * 360.0;

            // Display the position (simplified)
            printf("  %s is at angle: %.2f degrees\n", bodies[i].name, angle);
        }
        sleep(1); // Pause for a moment to simulate the passage of time
    }
}

int main() {
    CelestialBody solar_system[NUM_CELESTIAL_BODIES];

    initialize_solar_system(solar_system);
    print_solar_system_info(solar_system);
    simulate_orbits(solar_system);

    return 0;
}