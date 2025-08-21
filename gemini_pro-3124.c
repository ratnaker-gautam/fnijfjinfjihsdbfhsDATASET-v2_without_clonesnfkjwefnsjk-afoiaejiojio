//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: dynamic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

#define GRAVITY 9.81

typedef struct {
    double x, y;
    double vx, vy;
    double mass;
    double radius;
} Body;

Body bodies[100];
int numBodies = 0;

void addBody(double x, double y, double vx, double vy, double mass, double radius) {
    bodies[numBodies].x = x;
    bodies[numBodies].y = y;
    bodies[numBodies].vx = vx;
    bodies[numBodies].vy = vy;
    bodies[numBodies].mass = mass;
    bodies[numBodies].radius = radius;
    numBodies++;
}

void update(double dt) {
    for (int i = 0; i < numBodies; i++) {
        // Update velocity
        bodies[i].vx += dt * GRAVITY;
        bodies[i].vy += dt * GRAVITY;

        // Update position
        bodies[i].x += dt * bodies[i].vx;
        bodies[i].y += dt * bodies[i].vy;

        // Bounce off walls
        if (bodies[i].x < 0 || bodies[i].x > WINDOW_WIDTH) {
            bodies[i].vx *= -1;
        }
        if (bodies[i].y < 0 || bodies[i].y > WINDOW_HEIGHT) {
            bodies[i].vy *= -1;
        }
    }

    // Check for collisions
    for (int i = 0; i < numBodies; i++) {
        for (int j = i + 1; j < numBodies; j++) {
            double dx = bodies[i].x - bodies[j].x;
            double dy = bodies[i].y - bodies[j].y;
            double dist = sqrt(dx * dx + dy * dy);

            if (dist < bodies[i].radius + bodies[j].radius) {
                // Collision!
                double m1 = bodies[i].mass;
                double m2 = bodies[j].mass;
                double v1x = bodies[i].vx;
                double v1y = bodies[i].vy;
                double v2x = bodies[j].vx;
                double v2y = bodies[j].vy;

                // Calculate new velocities
                bodies[i].vx = (v1x * (m1 - m2) + 2 * m2 * v2x) / (m1 + m2);
                bodies[i].vy = (v1y * (m1 - m2) + 2 * m2 * v2y) / (m1 + m2);
                bodies[j].vx = (v2x * (m2 - m1) + 2 * m1 * v1x) / (m1 + m2);
                bodies[j].vy = (v2y * (m2 - m1) + 2 * m1 * v1y) / (m1 + m2);
            }
        }
    }
}

void draw() {
    // Clear the screen
    system("clear");

    // Draw the bodies
    for (int i = 0; i < numBodies; i++) {
        int x = (int)bodies[i].x;
        int y = (int)bodies[i].y;
        int radius = (int)bodies[i].radius;

        for (int j = -radius; j <= radius; j++) {
            for (int k = -radius; k <= radius; k++) {
                if (j * j + k * k <= radius * radius) {
                    printf("X");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("\n");
    }
}

int main() {
    // Initialize the bodies
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        double x = rand() % WINDOW_WIDTH;
        double y = rand() % WINDOW_HEIGHT;
        double vx = (rand() % 200) / 100.0 - 1.0;
        double vy = (rand() % 200) / 100.0 - 1.0;
        double mass = rand() % 10 + 1;
        double radius = sqrt(mass) / 2;
        addBody(x, y, vx, vy, mass, radius);
    }

    // Main loop
    while (1) {
        // Update the simulation
        update(0.01);

        // Draw the simulation
        draw();
    }

    return 0;
}