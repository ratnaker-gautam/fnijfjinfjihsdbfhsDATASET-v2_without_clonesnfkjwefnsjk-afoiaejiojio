//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant
#define PI 3.14159

struct planet {
    double mass;
    double radius;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
};

void calculate_acceleration(struct planet *planet1, struct planet *planet2, double *ax, double *ay, double *az) {
    double dx = planet2->x - planet1->x;
    double dy = planet2->y - planet1->y;
    double dz = planet2->z - planet1->z;
    double dist = sqrt(dx * dx + dy * dy + dz * dz);
    double force = G * planet1->mass * planet2->mass / (dist * dist);
    *ax = force * dx / dist;
    *ay = force * dy / dist;
    *az = force * dz / dist;
}

void update_velocity(struct planet *planet, double dt, double ax, double ay, double az) {
    planet->vx += ax * dt;
    planet->vy += ay * dt;
    planet->vz += az * dt;
}

void update_position(struct planet *planet, double dt) {
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
    planet->z += planet->vz * dt;
}

void simulate_gravity(struct planet *planets, int n_planets, double dt) {
    for (int i = 0; i < n_planets; i++) {
        struct planet *planet1 = &planets[i];
        for (int j = i + 1; j < n_planets; j++) {
            struct planet *planet2 = &planets[j];
            double ax, ay, az;
            calculate_acceleration(planet1, planet2, &ax, &ay, &az);
            update_velocity(planet1, dt, ax, ay, az);
            update_velocity(planet2, dt, -ax, -ay, -az);
        }
        update_position(planet1, dt);
    }
}

int main() {
    struct planet planets[] = {
        {1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {1.0, 1.0, 2.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {1.0, 1.0, 3.0, 0.0, 0.0, 0.0, 0.0, 0.0}
    };

    int n_planets = sizeof(planets) / sizeof(planets[0]);
    double dt = 0.01;

    for (int i = 0; i < 1000; i++) {
        simulate_gravity(planets, n_planets, dt);
    }

    for (int i = 0; i < n_planets; i++) {
        printf("%d: %f %f %f\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}