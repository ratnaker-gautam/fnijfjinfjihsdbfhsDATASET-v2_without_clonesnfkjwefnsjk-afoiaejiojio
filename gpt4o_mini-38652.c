//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // gravitational constant
#define PI 3.14159265358979323846
#define TIMESTEP 0.01 // seconds
#define MAX_BODIES 100
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24

typedef struct {
    double mass;
    double position[2]; // x, y
    double velocity[2]; // vx, vy
    char symbol;       // representation of the body
} CelestialBody;

CelestialBody bodies[MAX_BODIES];
int bodyCount = 0;

void addBody(double mass, double x, double y, double vx, double vy, char symbol) {
    if (bodyCount >= MAX_BODIES) {
        fprintf(stderr, "Error: Maximum number of bodies exceeded.\n");
        return;
    }
    bodies[bodyCount].mass = mass;
    bodies[bodyCount].position[0] = x;
    bodies[bodyCount].position[1] = y;
    bodies[bodyCount].velocity[0] = vx;
    bodies[bodyCount].velocity[1] = vy;
    bodies[bodyCount].symbol = symbol;
    bodyCount++;
}

void updatePosition(CelestialBody *body) {
    body->position[0] += body->velocity[0] * TIMESTEP;
    body->position[1] += body->velocity[1] * TIMESTEP;
}

void applyGravity(CelestialBody *body1, CelestialBody *body2) {
    double dx = body2->position[0] - body1->position[0];
    double dy = body2->position[1] - body1->position[1];
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance < 1e-5) return; // prevent singularity

    double force = (G * body1->mass * body2->mass) / (distance * distance);
    double fx = (force * dx) / distance;
    double fy = (force * dy) / distance;

    body1->velocity[0] += fx / body1->mass * TIMESTEP;
    body1->velocity[1] += fy / body1->mass * TIMESTEP;
    body2->velocity[0] -= fx / body2->mass * TIMESTEP; // action-reaction
    body2->velocity[1] -= fy / body2->mass * TIMESTEP;
}

void updateSimulation() {
    for (int i = 0; i < bodyCount; i++) {
        updatePosition(&bodies[i]);
        for (int j = 0; j < bodyCount; j++) {
            if (i != j) {
                applyGravity(&bodies[i], &bodies[j]);
            }
        }
    }
}

void drawUniverse() {
    char universe[SCREEN_HEIGHT][SCREEN_WIDTH];
    
    // Clear universe
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            universe[y][x] = ' ';
        }
    }

    // Draw bodies
    for (int i = 0; i < bodyCount; i++) {
        int x = (int)(bodies[i].position[0] / 100) + SCREEN_WIDTH / 2; // scale and center
        int y = (int)(bodies[i].position[1] / 100) + SCREEN_HEIGHT / 2; // scale and center
        if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
            universe[y][x] = bodies[i].symbol;
        }
    }

    // Print universe
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            putchar(universe[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    addBody(5.972e24, 0.0, 0.0, 0.0, 0.0, 'E'); // Earth
    addBody(7.34767309e22, 384400000, 0.0, 0.0, 1022, 'M'); // Moon
    addBody(1.989e30, 1.496e11, 0.0, 0.0, 0.0, 'S'); // Sun

    printf("Starting Gravity Simulation...\n");
    
    for (int i = 0; i < 1000; i++) {
        printf("\033[H\033[J"); // Clear screen (Linux)
        drawUniverse();
        updateSimulation();
        usleep(100000); // 0.1 second delay
    }

    return 0;
}