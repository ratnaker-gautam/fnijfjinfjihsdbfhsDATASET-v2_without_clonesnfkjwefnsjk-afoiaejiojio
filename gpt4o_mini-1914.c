//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define GRAVITY_CONSTANT 6.67430e-11
#define TIME_STEP 1e-5
#define NUM_PLANETS 5
#define WIDTH 800
#define HEIGHT 600

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

Planet planets[NUM_PLANETS];

// Function to initialize planets with random parameters
void initialize_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = (double)(rand() % 1000 + 100); // mass between 100 and 1100
        planets[i].x = (double)(rand() % WIDTH);
        planets[i].y = (double)(rand() % HEIGHT);
        planets[i].vx = (double)(rand() % 10 - 5); // velocity x between -5 and 5
        planets[i].vy = (double)(rand() % 10 - 5); // velocity y between -5 and 5
    }
}

// Function to update the positions of the planets based on gravitational forces
void update_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                if (distance > 0) {
                    double force = (GRAVITY_CONSTANT * planets[i].mass * planets[j].mass) / (distance * distance);
                    double fx = force * (dx / distance);
                    double fy = force * (dy / distance);
                    planets[i].vx += fx / planets[i].mass * TIME_STEP;
                    planets[i].vy += fy / planets[i].mass * TIME_STEP;
                }
            }
        }
        // Update position based on velocity
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;

        // Wrap around screen edges
        if (planets[i].x < 0) planets[i].x += WIDTH;
        if (planets[i].x > WIDTH) planets[i].x -= WIDTH;
        if (planets[i].y < 0) planets[i].y += HEIGHT;
        if (planets[i].y > HEIGHT) planets[i].y -= HEIGHT;
    }
}

// Function to display the planets
void display_planets() {
    printf("\033[H\033[J"); // Clear the console
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Position (%.2f, %.2f), Velocity (%.2f, %.2f), Mass %.2f\n",
               i + 1, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy, planets[i].mass);
    }
}

int main() {
    srand(time(NULL));
    initialize_planets();

    while (1) {
        display_planets();
        update_planets();
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}