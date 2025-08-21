//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define G 6.674e-11 // Gravitational constant

// Structure for planet data
typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

// Function to calculate force between two planets
void calculate_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double fx = -G * p1->mass * p2->mass * dx / (r*r*r);
    double fy = -G * p1->mass * p2->mass * dy / (r*r*r);
    double fz = -G * p1->mass * p2->mass * dz / (r*r*r);
    p1->vx += fx / p1->mass;
    p1->vy += fy / p1->mass;
    p1->vz += fz / p1->mass;
    p2->vx -= fx / p2->mass;
    p2->vy -= fy / p2->mass;
    p2->vz -= fz / p2->mass;
}

// Function for planet movement
void *move_planet(void *arg) {
    Planet *p = (Planet*) arg;
    while(1) {
        p->x += p->vx;
        p->y += p->vy;
        p->z += p->vz;
        usleep(100000);
    }
    return NULL;
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize planets
    Planet sun = {1e30, 0, 0, 0, 0, 0};
    Planet earth = {5.97e24, 1e8, 0, 0, 0, 29700};
    Planet moon = {7.35e22, 1e8 + 384400, 0, 0, 0, 1000};

    // Create threads for planet movement
    pthread_t thread_id[3];
    pthread_create(&thread_id[0], NULL, move_planet, &sun);
    pthread_create(&thread_id[1], NULL, move_planet, &earth);
    pthread_create(&thread_id[2], NULL, move_planet, &moon);

    // Join threads
    for(int i=0; i<3; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}