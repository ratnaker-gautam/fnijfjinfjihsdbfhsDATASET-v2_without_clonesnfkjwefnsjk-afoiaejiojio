//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct planet {
    double x;
    double y;
    double z;
    double mass;
};

double distance(struct planet p1, struct planet p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    double dz = p1.z - p2.z;
    return sqrt(dx*dx + dy*dy + dz*dz);
}

void grav_calc(struct planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i+1; j < num_planets; j++) {
            struct planet p1 = planets[i];
            struct planet p2 = planets[j];
            double dist = distance(p1, p2);
            double G = 6.674e-11;
            double force = (G * p1.mass * p2.mass) / (dist * dist * dist);
            double vel_x = (p2.x - p1.x) * force / planets[i].mass;
            double vel_y = (p2.y - p1.y) * force / planets[i].mass;
            double vel_z = (p2.z - p1.z) * force / planets[i].mass;
            planets[i].x += vel_x * dt;
            planets[i].y += vel_y * dt;
            planets[i].z += vel_z * dt;
        }
    }
}

int main(void) {
    double dt = 1.0;
    int num_planets = 3;
    struct planet planets[num_planets];

    // initialize planets
    planets[0].x = 0.0;
    planets[0].y = 0.0;
    planets[0].z = 0.0;
    planets[0].mass = 1.0;

    planets[1].x = 10.0;
    planets[1].y = 0.0;
    planets[1].z = 0.0;
    planets[1].mass = 2.0;

    planets[2].x = 0.0;
    planets[2].y = 10.0;
    planets[2].z = 0.0;
    planets[2].mass = 3.0;

    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (x,y,z,mass) = (%f,%f,%f,%f)\n", i+1, planets[i].x, planets[i].y, planets[i].z, planets[i].mass);
    }

    while (1) {
        grav_calc(planets, num_planets, dt);
        for (int i = 0; i < num_planets; i++) {
            printf("Planet %d: (x,y,z,mass) = (%f,%f,%f,%f)\n", i+1, planets[i].x, planets[i].y, planets[i].z, planets[i].mass);
        }
        printf("\n");
    }

    return 0;
}