//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: Alan Turing
/* Alan Turing's Celestial Symphony */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

/* Celestial object properties */
typedef struct {
    double mass;     // Mass in kilograms
    double radius;   // Radius in kilometers
    double x;        // X-coordinate in kilometers
    double y;        // Y-coordinate in kilometers
    double vx;       // Velocity in the x-axis in kilometers per second
    double vy;       // Velocity in the y-axis in kilometers per second
} celestial_object;

/* Initialize celestial objects */
celestial_object sun = {
    .mass    = 1.989e30,   // Solar mass
    .radius  = 695508,      // Solar radius
    .x       = 0,          // At the center of the Solar System
    .y       = 0,
    .vx      = 0,
    .vy      = 0
};

celestial_object earth = {
    .mass    = 5.972e24,   // Earth mass
    .radius  = 6371.01,     // Earth radius
    .x       = 1.496e8,    // Distance from Earth to the Sun in kilometers
    .y       = 0,
    .vx      = 0,
    .vy      = -30000      // Tangential velocity at 1 AU
};

celestial_object moon = {
    .mass    = 7.347e22,   // Moon mass
    .radius  = 1737,        // Moon radius
    .x       = 3.844e5,    // Distance from Moon to Earth in kilometers
    .y       = 0,
    .vx      = 0,
    .vy      = -1022       // Tangential velocity at the Moon's distance to Earth
};

/* Gravitational constant */
const double G = 6.67e-11;

/* Calculate the gravitational force between two objects */
double gravity(celestial_object obj1, celestial_object obj2) {
    double dx = obj2.x - obj1.x;
    double dy = obj2.y - obj1.y;
    double distance = sqrt(dx * dx + dy * dy);
    return (G * obj1.mass * obj2.mass) / (distance * distance);
}

/* Update the velocities and positions of the objects */
void update_celestial_objects(celestial_object *objects, size_t num_objects, double dt) {
    for (size_t i = 0; i < num_objects; i++) {
        double fx = 0, fy = 0;  // Force components
        for (size_t j = 0; j < num_objects; j++) {
            if (i != j) {
                double force = gravity(objects[i], objects[j]);
                double dx = objects[j].x - objects[i].x;
                double dy = objects[j].y - objects[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                fx += force * dx / distance;
                fy += force * dy / distance;
            }
        }
        objects[i].vx += fx * dt / objects[i].mass;
        objects[i].vy += fy * dt / objects[i].mass;
        objects[i].x += objects[i].vx * dt;
        objects[i].y += objects[i].vy * dt;
    }
}

/* Main function */
int main() {
    /* Simulate the Solar System for 100 days */
    double dt = 60 * 60 * 24 / 100.0;  // Timestep in seconds
    for (int i = 0; i < 24 * 100; i++) {
        update_celestial_objects(&sun, 1, dt);
        update_celestial_objects(&earth, 1, dt);
        update_celestial_objects(&moon, 1, dt);
    }

    /* Print the final positions of the objects */
    printf("Sun:\n");
    printf("  X: %lf km\n", sun.x);
    printf("  Y: %lf km\n", sun.y);
    printf("Earth:\n");
    printf("  X: %lf km\n", earth.x);
    printf("  Y: %lf km\n", earth.y);
    printf("Moon:\n");
    printf("  X: %lf km\n", moon.x);
    printf("  Y: %lf km\n", moon.y);

    return 0;
}