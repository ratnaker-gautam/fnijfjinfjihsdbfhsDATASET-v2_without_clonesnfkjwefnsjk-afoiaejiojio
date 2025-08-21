//MISTRAL-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: satisfied
#include <stdio.h>
#include <math.h>

#define G 6.6743E-11 // gravitational constant
#define M_SUN 1.989E30 // mass of the sun

typedef struct {
    double x, y; // position
    double mass, radius; // properties
} planet;

double dist(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2-x1, 2) + pow(y2-y1, 2));
}

void update_positions(planet *planets, double dt) {
    for (int i = 0; i < 5; i++) {
        double sum_force = 0;
        for (int j = 0; j < 5; j++) {
            if (i != j) {
                double mass_j = planets[j].mass;
                double x_ij = planets[i].x - planets[j].x;
                double y_ij = planets[i].y - planets[j].y;
                double distance = dist(x_ij, y_ij, 0, 0);
                double force = G * mass_j * (planets[i].mass / pow(distance, 2));
                sum_force += force;
            }
        }
        double dx = sum_force * dt;
        double dy = 0;
        planets[i].x += dx;
        planets[i].y += dy;
    }
}

void print_positions(planet *planets) {
    printf("Planet positions:\n");
    for (int i = 0; i < 5; i++) {
        printf("Planet %d: (%lf, %lf)\n", i+1, planets[i].x, planets[i].y);
    }
}

int main() {
    planet planets[5];
    planets[0].x = 0; planets[0].y = 0; planets[0].mass = M_SUN; planets[0].radius = 6.96342E8;
    planets[1].x = 1.496E11; planets[1].y = 0; planets[1].mass = 5.972E24; planets[1].radius = 6.371E6;
    planets[2].x = -2.279E11; planets[2].y = 0; planets[2].mass = 7.348E22; planets[2].radius = 7.042E7;
    planets[3].x = -3.141E11; planets[3].y = 0.0001371E11; planets[3].mass = 1.024E23; planets[3].radius = 6.774E7;
    planets[4].x = 5.203E11; planets[4].y = 0.0000405E11; planets[4].mass = 1.022E23; planets[4].radius = 6.371E7;

    double dt = 86400; // one day

    for (int i = 0; i < 10; i++) {
        update_positions(planets, dt);
        print_positions(planets);
    }

    return 0;
}