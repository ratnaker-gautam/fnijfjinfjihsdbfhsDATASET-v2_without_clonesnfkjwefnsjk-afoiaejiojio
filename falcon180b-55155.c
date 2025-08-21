//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: inquisitive
// C Physics Simulation Example Program
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_BODIES 100
#define G 6.674e-11
#define TIME_STEP 0.01

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Body;

void init(Body bodies[], int num_bodies) {
    srand(time(NULL));
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x = rand() % 1000 - 500;
        bodies[i].y = rand() % 1000 - 500;
        bodies[i].z = rand() % 1000 - 500;
        bodies[i].vx = (rand() % 100 - 50) / 50.0;
        bodies[i].vy = (rand() % 100 - 50) / 50.0;
        bodies[i].vz = (rand() % 100 - 50) / 50.0;
        bodies[i].mass = rand() % 1000 + 1;
    }
}

void calculate_forces(Body bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = 0; j < num_bodies; j++) {
            if (i!= j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dz = bodies[j].z - bodies[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                bodies[i].ax -= G * bodies[j].mass * dx / (r * r * r);
                bodies[i].ay -= G * bodies[j].mass * dy / (r * r * r);
                bodies[i].az -= G * bodies[j].mass * dz / (r * r * r);
            }
        }
    }
}

void update_positions(Body bodies[], int num_bodies, double dt) {
    for (int i = 0; i < num_bodies; i++) {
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
        printf("Body %d: (%f, %f, %f)\n", i + 1, bodies[i].x, bodies[i].y, bodies[i].z);
    }
}

int main() {
    int num_bodies = 10;
    Body bodies[MAX_BODIES];
    init(bodies, num_bodies);

    while (1) {
        calculate_forces(bodies, num_bodies);
        update_positions(bodies, num_bodies, TIME_STEP);
        print_bodies(bodies, num_bodies);
        printf("\n");
        fflush(stdout);
        usleep(16666);
    }

    return 0;
}