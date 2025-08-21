//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 10
#define GRAVITY_CONSTANT 6.674e-11
#define TIME_STEP 0.01

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Planet;

Planet planets[NUM_PLANETS];

void init_planets() {
    srand(time(0));

    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = rand() % 1000 - 500;
        planets[i].y = rand() % 1000 - 500;
        planets[i].z = rand() % 1000 - 500;

        planets[i].vx = (rand() % 100 - 50) / 50.0;
        planets[i].vy = (rand() % 100 - 50) / 50.0;
        planets[i].vz = (rand() % 100 - 50) / 50.0;

        planets[i].mass = rand() % 1000 + 1;
    }
}

void calculate_forces(Planet planet1, Planet planet2) {
    double dx = planet2.x - planet1.x;
    double dy = planet2.y - planet1.y;
    double dz = planet2.z - planet1.z;

    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    if (distance == 0) return;

    double force_magnitude = GRAVITY_CONSTANT * planet1.mass * planet2.mass / (distance * distance);

    planet1.ax -= force_magnitude * dx / distance;
    planet1.ay -= force_magnitude * dy / distance;
    planet1.az -= force_magnitude * dz / distance;

    planet2.ax += force_magnitude * dx / distance;
    planet2.ay += force_magnitude * dy / distance;
    planet2.az += force_magnitude * dz / distance;
}

void update_planet(Planet planet, double dt) {
    planet.vx += planet.ax * dt;
    planet.vy += planet.ay * dt;
    planet.vz += planet.az * dt;

    planet.x += planet.vx * dt;
    planet.y += planet.vy * dt;
    planet.z += planet.vz * dt;
}

void simulate(double dt) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            calculate_forces(planets[i], planets[j]);
        }
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        update_planet(planets[i], dt);
    }
}

int main() {
    init_planets();

    double dt = TIME_STEP;

    while (1) {
        simulate(dt);
        dt *= 0.9;

        for (int i = 0; i < NUM_PLANETS; i++) {
            printf("Planet %d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z);
        }

        printf("\n");
    }

    return 0;
}