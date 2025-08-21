//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: single-threaded
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define SUN_RADIUS 3
#define ORBIT_RADIUS 50
#define NUM_PLANETS 8

typedef struct {
    char name[10];
    double orbitRadius;
    double angle; // in radians
    double speed; // radians per update
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planets' properties
    const char* names[NUM_PLANETS] = {"Mercury", "Venus", "Earth", "Mars", 
                                       "Jupiter", "Saturn", "Uranus", "Neptune"};
    const double orbits[NUM_PLANETS] = {ORBIT_RADIUS * 0.39, 
                                         ORBIT_RADIUS * 0.72, 
                                         ORBIT_RADIUS * 1.0, 
                                         ORBIT_RADIUS * 1.52, 
                                         ORBIT_RADIUS * 5.2, 
                                         ORBIT_RADIUS * 9.58, 
                                         ORBIT_RADIUS * 19.22, 
                                         ORBIT_RADIUS * 30.05};
    const double speeds[NUM_PLANETS] = {0.241, 0.615, 1.0, 0.524,
                                         0.083, 0.033, 0.012, 0.005};

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].orbitRadius = orbits[i];
        planets[i].angle = 0.0; // Start at 0 radians
        planets[i].speed = speeds[i];
    }
}

void updatePlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed; // Increment angle based on speed
        if (planets[i].angle > 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // Keep angle in 0 to 2 PI
        }
    }
}

void drawSolarSystem(const Planet planets[]) {
    // Draw the solar system in a simple text format
    printf("\n");
    printf("       *        \n"); // Simulated Sun
    printf("      ***       \n");
    printf("    *     *     \n");
    printf("   *       *    \n");
    printf("    *     *     \n");
    printf("      ***       \n"); // End of Sun representation
    printf("       *        \n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].orbitRadius * cos(planets[i].angle);
        double y = planets[i].orbitRadius * sin(planets[i].angle);
        printf("%s: (%.2f, %.2f)\n", planets[i].name, x, y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    
    initializePlanets(planets);

    for (int t = 0; t < 100; t++) { // Run for 100 time steps
        printf("Time: %d\n", t);
        drawSolarSystem(planets);
        updatePlanets(planets);
        sleep(1); // Delay for 1 second for visualization
    }

    return 0;
}