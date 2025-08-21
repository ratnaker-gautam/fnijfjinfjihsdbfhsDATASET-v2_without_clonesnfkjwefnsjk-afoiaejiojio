//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SIZE 1000
#define G 6.674e-11

typedef struct {
    double x, y, z, vx, vy, vz, ax, ay, az, mass;
} Planet;

void init(Planet planet[], int num_planets) {
    srand(time(NULL));
    for (int i = 0; i < num_planets; i++) {
        planet[i].x = rand() % SIZE;
        planet[i].y = rand() % SIZE;
        planet[i].z = rand() % SIZE;
        planet[i].vx = (rand() % 2000) - 1000;
        planet[i].vy = (rand() % 2000) - 1000;
        planet[i].vz = (rand() % 2000) - 1000;
        planet[i].ax = planet[i].vy;
        planet[i].ay = planet[i].vx;
        planet[i].az = 0;
        planet[i].mass = (rand() % 10000) + 1000;
    }
}

void move(Planet planet[], int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            if (i!= j) {
                double dx = planet[j].x - planet[i].x;
                double dy = planet[j].y - planet[i].y;
                double dz = planet[j].z - planet[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = G * planet[i].mass * planet[j].mass / (r * r);
                planet[i].ax += f * dx / r;
                planet[i].ay += f * dy / r;
                planet[i].az += f * dz / r;
            }
        }
        planet[i].vx += planet[i].ax * dt;
        planet[i].vy += planet[i].ay * dt;
        planet[i].vz += planet[i].az * dt;
        planet[i].x += planet[i].vx * dt;
        planet[i].y += planet[i].vy * dt;
        planet[i].z += planet[i].vz * dt;
    }
}

void draw(Planet planet[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%d, %d, %d) -> (%d, %d, %d)\n", i + 1, planet[i].x, planet[i].y, planet[i].z, planet[i].vx, planet[i].vy, planet[i].vz);
    }
}

int main() {
    int num_planets = 10;
    Planet planets[num_planets];
    init(planets, num_planets);
    double dt = 0.1;
    int steps = 10000;

    for (int i = 0; i < steps; i++) {
        move(planets, num_planets, dt);
    }

    draw(planets, num_planets);

    return 0;
}