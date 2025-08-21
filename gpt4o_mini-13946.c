//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_BODIES 8
#define PI 3.14159265358979323846

typedef struct {
    const char *name;
    double distance; // distance from the sun in millions of km
    double speed;    // speed in km/s
    double angle;    // current angle in radians
} CelestialBody;

void initialize_bodies(CelestialBody bodies[]) {
    bodies[0] = (CelestialBody){"Mercury", 57.91, 47.87, 0.0};
    bodies[1] = (CelestialBody){"Venus", 108.21, 35.02, 0.0};
    bodies[2] = (CelestialBody){"Earth", 149.60, 29.78, 0.0};
    bodies[3] = (CelestialBody){"Mars", 227.92, 24.07, 0.0};
    bodies[4] = (CelestialBody){"Jupiter", 778.57, 13.07, 0.0};
    bodies[5] = (CelestialBody){"Saturn", 1433.53, 9.69, 0.0};
    bodies[6] = (CelestialBody){"Uranus", 2872.46, 6.81, 0.0};
    bodies[7] = (CelestialBody){"Neptune", 4495.06, 5.43, 0.0};
}

void update_positions(CelestialBody bodies[], double time_step) {
    for (int i = 0; i < NUM_BODIES; ++i) {
        bodies[i].angle += (bodies[i].speed * time_step) / bodies[i].distance; // update angle
        if (bodies[i].angle >= 2 * PI) {
            bodies[i].angle -= 2 * PI; // wrap angle
        }
    }
}

void display_positions(CelestialBody bodies[]) {
    printf("\nCurrent Positions of Celestial Bodies:\n");
    for (int i = 0; i < NUM_BODIES; ++i) {
        double x = bodies[i].distance * cos(bodies[i].angle);
        double y = bodies[i].distance * sin(bodies[i].angle);
        printf("%s: Position (X: %.2f, Y: %.2f) Distance from Sun: %.2f million km\n",
               bodies[i].name, x, y, bodies[i].distance);
    }
}

int main() {
    CelestialBody bodies[NUM_BODIES];
    initialize_bodies(bodies);

    double time_step = 1.0; // seconds
    int iterations = 3600; // total iterations

    for (int t = 0; t < iterations; ++t) {
        update_positions(bodies, time_step);
        display_positions(bodies);
        usleep(500000); // sleep for 0.5 seconds for visualization
    }

    return 0;
}