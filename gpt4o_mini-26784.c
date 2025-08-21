//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: introspective
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265358979323846

typedef struct {
    char *name;
    double distance;  // distance from the Sun in millions of kilometers
    double size;      // radius in kilometers
    double orbitTime; // time to complete one orbit around the Sun in Earth days
    double angle;     // current angle in orbit in radians
} Planet;

void update_planet_position(Planet* planet, double timeStep) {
    planet->angle += (2 * PI / planet->orbitTime) * timeStep; 
    if (planet->angle >= 2 * PI) {
        planet->angle -= 2 * PI; 
    }
}

void draw_solar_system(Planet planets[]) {
    printf("\e[1;1H\e[2J"); // Clear the screen
    printf("Visualizing the Solar System:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s: (x: %.2f, y: %.2f) \n", planets[i].name, x, y);
    }
}

void simulate_solar_system(double simulationTime) {
    Planet planets[NUM_PLANETS] = {
        {"Mercury", 57.91, 2439.7, 88, 0},
        {"Venus", 108.2, 6051.8, 225, 0},
        {"Earth", 149.6, 6371.0, 365, 0},
        {"Mars", 227.9, 3389.5, 687, 0},
        {"Jupiter", 778.3, 69911, 4333, 0},
        {"Saturn", 1427, 58232, 10759, 0},
        {"Uranus", 2871, 25362, 30687, 0},
        {"Neptune", 4497.1, 24622, 60190, 0}
    };

    double timeStep = 1.0; // Seconds per iteration in simulation
    double totalSteps = simulationTime / timeStep;

    for (int step = 0; step < totalSteps; step++) {
        draw_solar_system(planets);
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_planet_position(&planets[i], timeStep);
        }
        usleep(100000); // Sleep for 0.1 seconds (100ms)
    }
}

int main() {
    printf("Solar System Simulation\n");
    printf("=======================\n");

    double simulationTime = 10.0; // Simulate for 10 seconds
    simulate_solar_system(simulationTime);

    printf("\nSimulation complete.\n");
    return 0;
}