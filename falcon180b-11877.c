//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of planets in the solar system
#define NUM_PLANETS 8

// Define the planets
struct planet {
    char name[20];
    double distance_from_sun;
    double mass;
    double radius;
    double period;
};

// Define the solar system
struct solar_system {
    struct planet planets[NUM_PLANETS];
};

// Define the main function
int main() {
    // Initialize the solar system
    struct solar_system solar_system = {
       .planets = {
            { "Mercury", 0.39, 0.06, 0.24, 88.3 },
            { "Venus", 0.72, 0.82, 0.95, 225.0 },
            { "Earth", 1.00, 1.00, 1.00, 365.25 },
            { "Mars", 1.52, 0.11, 0.53, 686.98 },
            { "Jupiter", 5.20, 318.0, 11.20, 4332.6 },
            { "Saturn", 9.58, 95.0, 9.14, 10759.0 },
            { "Uranus", 19.18, 14.6, 4.00, 30685.0 },
            { "Neptune", 30.07, 17.1, 3.88, 60190.0 }
        }
    };

    // Print the solar system
    printf("Solar System:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: %s\n", i+1, solar_system.planets[i].name);
        printf("Distance from sun: %.2f AU\n", solar_system.planets[i].distance_from_sun);
        printf("Mass: %.2f Earth masses\n", solar_system.planets[i].mass);
        printf("Radius: %.2f Earth radii\n", solar_system.planets[i].radius);
        printf("Period: %.2f Earth years\n", solar_system.planets[i].period);
        printf("\n");
    }

    return 0;
}