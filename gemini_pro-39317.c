//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y; // position
    double vx, vy; // velocity
    double m; // mass
} planet;

// gravitational constant
#define G 6.674e-11

// calculate the force between two planets
void calc_force(planet *p1, planet *p2) {
    // distance between planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dist = sqrt(dx * dx + dy * dy);

    // calculate force
    double force = (G * p1->m * p2->m) / (dist * dist);

    // calculate direction of force
    double angle = atan2(dy, dx);

    // apply force to planets
    p1->vx += force * cos(angle) / p1->m;
    p1->vy += force * sin(angle) / p1->m;
    p2->vx -= force * cos(angle) / p2->m;
    p2->vy -= force * sin(angle) / p2->m;
}

// update the positions and velocities of the planets
void update_planets(planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        // update position
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;

        // update velocity
        for (int j = 0; j < num_planets; j++) {
            if (i == j) continue;
            calc_force(&planets[i], &planets[j]);
        }
    }
}

// draw the planets
void draw_planets(planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i, planets[i].x, planets[i].y);
    }
}

int main() {
    // create planets
    planet planets[] = {
        {0, 0, 0, 0, 1e24}, // sun
        {1e11, 0, 0, -1e4, 5e23}, // mercury
        {2e11, 0, 0, 1e4, 1e25}, // venus
        {3e11, 0, 0, -2e4, 6e24}, // earth
        {4e11, 0, 0, 3e4, 7e24}, // mars
        {5e11, 0, 0, -4e4, 2e25}, // jupiter
        {6e11, 0, 0, 5e4, 3e25}, // saturn
        {7e11, 0, 0, -6e4, 1e25}, // uranus
        {8e11, 0, 0, 7e4, 2e25}, // neptune
    };
    int num_planets = sizeof(planets) / sizeof(planet);

    // time step
    double dt = 1e3;

    // simulation time
    double t = 0;

    // run simulation
    while (t < 1e8) {
        // update planets
        update_planets(planets, num_planets, dt);

        // draw planets
        draw_planets(planets, num_planets);

        // update time
        t += dt;
    }

    return 0;
}