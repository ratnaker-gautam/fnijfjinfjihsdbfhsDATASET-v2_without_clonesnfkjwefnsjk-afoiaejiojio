//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.674e-11

struct Planet {
    double x, y, z;
    double vx, vy, vz;
    double mass;
};

struct Planet planets[] = {
    {0, 0, 0, 0, 0, 1},
    {5.9, 0, 0, 1.8, 0, 0.000003},
    {11.2, 0, 0, 2.5, 0, 0.000003},
    {17.1, 0, 0, 3.2, 0, 0.000003},
    {23.4, 0, 0, 4.0, 0, 0.000003},
    {29.7, 0, 0, 4.7, 0, 0.000003},
    {34.7, 0, 0, 5.5, 0, 0.000003},
    {39.2, 0, 0, 6.4, 0, 0.000003},
    {43.5, 0, 0, 7.3, 0, 0.000003},
    {47.4, 0, 0, 8.2, 0, 0.000003}
};

void draw_planets() {
    for(int i = 0; i < 10; i++) {
        printf("O");
    }
}

void update_planets() {
    for(int i = 0; i < 10; i++) {
        planets[i].x += planets[i].vx;
        planets[i].y += planets[i].vy;
        planets[i].z += planets[i].vz;
    }
}

int main() {
    srand(time(0));
    double dt = 0.0001;
    double t = 0;

    while(1) {
        system("clear");
        draw_planets();
        printf("\n");

        for(int i = 0; i < 10; i++) {
            for(int j = 0; j < 10; j++) {
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double dz = planets[i].z - planets[j].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);

                if(r < 1) {
                    planets[i].vx += dx * planets[j].mass * dt;
                    planets[i].vy += dy * planets[j].mass * dt;
                    planets[i].vz += dz * planets[j].mass * dt;
                }
            }
        }

        for(int i = 0; i < 10; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
            planets[i].z += planets[i].vz * dt;
        }

        t += dt;

        if(t > 10) {
            t = 0;
        }
    }

    return 0;
}