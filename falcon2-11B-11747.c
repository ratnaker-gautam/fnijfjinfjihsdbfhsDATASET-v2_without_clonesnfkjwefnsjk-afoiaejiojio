//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int x;
    int y;
    int z;
} vector3d;

typedef struct {
    vector3d position;
    vector3d velocity;
    vector3d acceleration;
} body;

void initialize_bodies(body bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].position.x = rand() % 1000;
        bodies[i].position.y = rand() % 1000;
        bodies[i].position.z = rand() % 1000;
        bodies[i].velocity.x = 0;
        bodies[i].velocity.y = 0;
        bodies[i].velocity.z = 0;
        bodies[i].acceleration.x = 0;
        bodies[i].acceleration.y = 0;
        bodies[i].acceleration.z = 0;
    }
}

void move_bodies(body bodies[], int num_bodies, double dt) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].position.x += bodies[i].velocity.x * dt;
        bodies[i].position.y += bodies[i].velocity.y * dt;
        bodies[i].position.z += bodies[i].velocity.z * dt;
        bodies[i].velocity.x += bodies[i].acceleration.x * dt;
        bodies[i].velocity.y += bodies[i].acceleration.y * dt;
        bodies[i].velocity.z += bodies[i].acceleration.z * dt;
    }
}

void apply_gravity(body bodies[], int num_bodies, double G, double m1, double m2) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            if (i!= j) {
                double dx = bodies[j].position.x - bodies[i].position.x;
                double dy = bodies[j].position.y - bodies[i].position.y;
                double dz = bodies[j].position.z - bodies[i].position.z;
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = -G * m1 * m2 / distance;
                bodies[i].acceleration.x += force * dx / distance;
                bodies[i].acceleration.y += force * dy / distance;
                bodies[i].acceleration.z += force * dz / distance;
                bodies[j].acceleration.x -= force * dx / distance;
                bodies[j].acceleration.y -= force * dy / distance;
                bodies[j].acceleration.z -= force * dz / distance;
            }
        }
    }
}

void print_bodies(body bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        printf("Body %d:\n", i + 1);
        printf("Position: (%d, %d, %d)\n", bodies[i].position.x, bodies[i].position.y, bodies[i].position.z);
        printf("Velocity: (%d, %d, %d)\n", bodies[i].velocity.x, bodies[i].velocity.y, bodies[i].velocity.z);
        printf("Acceleration: (%d, %d, %d)\n", bodies[i].acceleration.x, bodies[i].acceleration.y, bodies[i].acceleration.z);
        printf("\n");
    }
}

int main() {
    int num_bodies = 100;
    body bodies[num_bodies];
    initialize_bodies(bodies, num_bodies);
    double G = 6.6743e-11;
    double m1 = 1.989e30;
    double m2 = 5.972e24;
    double dt = 0.1;
    for (int i = 0; i < 10000; i++) {
        move_bodies(bodies, num_bodies, dt);
        apply_gravity(bodies, num_bodies, G, m1, m2);
        print_bodies(bodies, num_bodies);
    }
    return 0;
}