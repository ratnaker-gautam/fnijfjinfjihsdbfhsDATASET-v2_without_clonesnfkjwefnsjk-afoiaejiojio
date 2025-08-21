//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_BODIES 100
#define G 6.674e-11
#define TIME_STEP 0.01
#define DT 0.001

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Body;

void init_bodies(Body bodies[], int num_bodies) {
    srand(time(NULL));
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x = rand() % 1000 - 500;
        bodies[i].y = rand() % 1000 - 500;
        bodies[i].z = rand() % 1000 - 500;
        bodies[i].vx = (rand() % 1000 - 500) / 100.0;
        bodies[i].vy = (rand() % 1000 - 500) / 100.0;
        bodies[i].vz = (rand() % 1000 - 500) / 100.0;
        bodies[i].mass = rand() % 1000;
    }
}

void advance_bodies(Body bodies[], int num_bodies, double dt) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = 0; j < num_bodies; j++) {
            if (i!= j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dz = bodies[j].z - bodies[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double force_magnitude = G * bodies[i].mass * bodies[j].mass / pow(r, 2);
                double ax = force_magnitude * dx / r;
                double ay = force_magnitude * dy / r;
                double az = force_magnitude * dz / r;
                bodies[i].ax += ax;
                bodies[i].ay += ay;
                bodies[i].az += az;
            }
        }
        bodies[i].vx += bodies[i].ax * dt;
        bodies[i].vy += bodies[i].ay * dt;
        bodies[i].vz += bodies[i].az * dt;
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

void print_bodies(Body bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        printf("Body %d: (%f, %f, %f)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
    }
}

int main() {
    Body bodies[MAX_BODIES];
    int num_bodies = 10;
    init_bodies(bodies, num_bodies);

    while (1) {
        advance_bodies(bodies, num_bodies, TIME_STEP);
        print_bodies(bodies, num_bodies);
        usleep(16667); // Sleep for 60 frames per second
    }

    return 0;
}