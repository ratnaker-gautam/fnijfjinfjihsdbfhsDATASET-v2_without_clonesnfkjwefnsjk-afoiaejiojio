//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define PI 3.14159265358979323846
#define EPS 1e-6
#define MAX_PLANETS 1000

typedef struct {
    double x, y, z, vx, vy, vz, ax, ay, az, mass;
} Planet;

Planet planets[MAX_PLANETS];
int num_planets = 0;

void init_planet(int i) {
    planets[i].x = rand() % 1000 - 500;
    planets[i].y = rand() % 1000 - 500;
    planets[i].z = rand() % 1000 - 500;
    planets[i].vx = rand() % 10 - 5;
    planets[i].vy = rand() % 10 - 5;
    planets[i].vz = rand() % 10 - 5;
    planets[i].ax = planets[i].vy;
    planets[i].ay = planets[i].vx;
    planets[i].az = planets[i].vz;
    planets[i].mass = rand() % 1000 + 1;
}

void draw_planet(int i) {
    printf("%.2f, %.2f, %.2f\n", planets[i].x, planets[i].y, planets[i].z);
}

void update_planet(int i) {
    double dx = planets[i].x - planets[0].x;
    double dy = planets[i].y - planets[0].y;
    double dz = planets[i].z - planets[0].z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * planets[0].mass * planets[i].mass / (r*r);
    planets[i].ax -= dx * f / r;
    planets[i].ay -= dy * f / r;
    planets[i].az -= dz * f / r;
    planets[i].vx += planets[i].ax;
    planets[i].vy += planets[i].ay;
    planets[i].vz += planets[i].az;
    planets[i].x += planets[i].vx;
    planets[i].y += planets[i].vy;
    planets[i].z += planets[i].vz;
}

void simulate(double dt) {
    for (int i = 0; i < num_planets; i++) {
        update_planet(i);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_PLANETS; i++) {
        init_planet(i);
    }
    num_planets = 1;
    while (num_planets < MAX_PLANETS) {
        init_planet(num_planets);
        num_planets++;
    }
    printf("Enter simulation time (s): ");
    double t = scanf("%lf", &t);
    while (t > 0) {
        double dt = t > EPS? EPS : t;
        simulate(dt);
        t -= dt;
        printf("%.2f\n", t);
    }
    return 0;
}