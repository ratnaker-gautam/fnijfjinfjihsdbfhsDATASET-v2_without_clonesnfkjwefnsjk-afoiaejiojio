//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.141592653589793238462643383279502884
#define NUM_BODIES 5
#define SIMULATION_STEPS 100

typedef struct {
    double x, y, mass;
    char name[20];
} Body;

void initializeBodies(Body bodies[]) {
    const char *names[] = {"Fuzzy", "Glimmer", "Whirl", "Yonder", "Doodle"};
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x = rand() % 200 - 100; // Random position between -100 and 100
        bodies[i].y = rand() % 200 - 100; // Random position between -100 and 100
        bodies[i].mass = (rand() % 100 + 1) / 10.0; // Mass between 0.1 and 10.0
        snprintf(bodies[i].name, 20, "%s_%d", names[i], rand() % 100);
    }
}

void printBodies(Body bodies[], int step) {
    printf("Step %d:\n", step);
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body: %s, Position: (%.2f, %.2f), Mass: %.2f\n", 
               bodies[i].name, bodies[i].x, bodies[i].y, bodies[i].mass);
    }
    printf("--------------------------\n");
}

void updateBodies(Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx*dx + dy*dy);
                double force = (bodies[i].mass * bodies[j].mass) / (distance * distance + 1e-5); // Avoid division by zero
                double angle = atan2(dy, dx);
                bodies[i].x += (force / bodies[i].mass) * cos(angle);
                bodies[i].y += (force / bodies[i].mass) * sin(angle);
            }
        }
        // Adding a surreal twist: oscillation of position
        bodies[i].x += 0.5 * sin(i + (double) rand() / RAND_MAX * 2 * PI);
        bodies[i].y += 0.5 * cos(i + (double) rand() / RAND_MAX * 2 * PI);
    }
}

int main() {
    srand(time(0));
    Body bodies[NUM_BODIES];
    initializeBodies(bodies);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printBodies(bodies, step);
        updateBodies(bodies);
    }

    printf("In this cosmic dance,\n");
    printf("Stars collided with dreams,\n");
    printf("Galaxies hummed like bees in a lavender fog.\n");
    printf("Amongst the chaos of gravity,\n");
    printf("They found solace in swirling orbits.\n");

    return 0;
}