//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 5
#define SPACE_WIDTH 50
#define SPACE_HEIGHT 20
#define G_CONSTANT 0.1

typedef struct {
    char name[20];
    float x, y;    // Position
    float mass;    // Mass of the planet
    float vx, vy;  // Velocity
} Planet;

Planet planets[NUM_PLANETS];

void initializePlanets() {
    snprintf(planets[0].name, 20, "Earth");
    planets[0].x = 10; planets[0].y = 10; planets[0].mass = 5.0; planets[0].vx = 0; planets[0].vy = 0;
    snprintf(planets[1].name, 20, "Mars");
    planets[1].x = 20; planets[1].y = 15; planets[1].mass = 1.0; planets[1].vx = 0; planets[1].vy = 0;
    snprintf(planets[2].name, 20, "Venus");
    planets[2].x = 30; planets[2].y = 5; planets[2].mass = 2.0; planets[2].vx = 0; planets[2].vy = 1;
    snprintf(planets[3].name, 20, "Jupiter");
    planets[3].x = 40; planets[3].y = 10; planets[3].mass = 10.0; planets[3].vx = 0; planets[3].vy = -1;
    snprintf(planets[4].name, 20, "Saturn");
    planets[4].x = 25; planets[4].y = 15; planets[4].mass = 8.0; planets[4].vx = 0; planets[4].vy = 2;
}

void updateVelocity() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                float dx = planets[j].x - planets[i].x;
                float dy = planets[j].y - planets[i].y;
                float distance = sqrt(dx * dx + dy * dy);
                
                if (distance > 0) { 
                    float force = (G_CONSTANT * planets[i].mass * planets[j].mass) / (distance * distance);
                    float ax = force * (dx / distance) / planets[i].mass;
                    float ay = force * (dy / distance) / planets[i].mass;
                    planets[i].vx += ax;
                    planets[i].vy += ay;
                }
            }
        }
    }
}

void updatePosition() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx;
        planets[i].y += planets[i].vy;

        // Boundary conditions
        if (planets[i].x < 0) planets[i].x = 0;
        if (planets[i].y < 0) planets[i].y = 0;
        if (planets[i].x >= SPACE_WIDTH) planets[i].x = SPACE_WIDTH - 1;
        if (planets[i].y >= SPACE_HEIGHT) planets[i].y = SPACE_HEIGHT - 1;
    }
}

void printSpace() {
    char space[SPACE_HEIGHT][SPACE_WIDTH];
    for (int i = 0; i < SPACE_HEIGHT; i++)
        for (int j = 0; j < SPACE_WIDTH; j++)
            space[i][j] = ' ';
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        int x = (int)planets[i].x;
        int y = (int)planets[i].y;
        if (y < SPACE_HEIGHT && x < SPACE_WIDTH) {
            space[y][x] = planets[i].name[0]; // Using first letter to represent planet
        }
    }

    for (int i = 0; i < SPACE_HEIGHT; i++) {
        for (int j = 0; j < SPACE_WIDTH; j++) {
            putchar(space[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    initializePlanets();
    
    while (1) {
        printf("\033[H\033[J"); // Clear screen
        updateVelocity();
        updatePosition();
        printSpace();
        usleep(500000); // Sleep for half a second
    }

    return 0;
}