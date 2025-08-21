//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    double x, y;
} Vector2D;

typedef struct {
    Vector2D pos, vel;
    double mass;
} Body;

Body bodies[10];

void initBodies() {
    for (int i = 0; i < 10; i++) {
        bodies[i].pos.x = rand() % WIDTH;
        bodies[i].pos.y = rand() % HEIGHT;
        bodies[i].vel.x = 0;
        bodies[i].vel.y = 0;
        bodies[i].mass = 1;
    }
}

void update(double dt) {
    // Calculate forces
    for (int i = 0; i < 10; i++) {
        for (int j = i + 1; j < 10; j++) {
            Vector2D r = {bodies[j].pos.x - bodies[i].pos.x, bodies[j].pos.y - bodies[i].pos.y};
            double dist = sqrt(r.x * r.x + r.y * r.y);
            double force = bodies[i].mass * bodies[j].mass / (dist * dist);
            Vector2D forceVector = {force * r.x / dist, force * r.y / dist};
            bodies[i].vel.x += forceVector.x / bodies[i].mass * dt;
            bodies[i].vel.y += forceVector.y / bodies[i].mass * dt;
            bodies[j].vel.x -= forceVector.x / bodies[j].mass * dt;
            bodies[j].vel.y -= forceVector.y / bodies[j].mass * dt;
        }
    }

    // Update positions
    for (int i = 0; i < 10; i++) {
        bodies[i].pos.x += bodies[i].vel.x * dt;
        bodies[i].pos.y += bodies[i].vel.y * dt;
    }
}

void draw() {
    // Clear the screen
    printf("\033[2J");
    printf("\033[0;0H");

    // Draw the bodies
    for (int i = 0; i < 10; i++) {
        printf("%.2f %.2f\n", bodies[i].pos.x, bodies[i].pos.y);
    }
}

int main() {
    srand(time(NULL));
    initBodies();

    double dt = 0.01;
    for (int i = 0; i < 1000; i++) {
        update(dt);
        draw();
    }

    return 0;
}