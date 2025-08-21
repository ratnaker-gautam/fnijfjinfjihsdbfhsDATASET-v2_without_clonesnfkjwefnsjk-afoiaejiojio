//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: detailed
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1 // Update time step in seconds
#define NUM_PLANETS 3

typedef struct {
    char name[20];
    double mass;       // Mass in kg
    double x, y;       // Position in meters
    double vx, vy;     // Velocity in meters/second
} Planet;

void print_planets(Planet planets[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("%s: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n",
               planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
    printf("\n");
}

void update_positions(Planet planets[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        double ax = 0, ay = 0;
        for (int j = 0; j < num_planets; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                if(distance > 0) { // Prevent division by zero
                    double force = G * planets[i].mass * planets[j].mass / (distance * distance);
                    ax += (force / planets[i].mass) * (dx / distance);
                    ay += (force / planets[i].mass) * (dy / distance);
                }
            }
        }
        planets[i].vx += ax * TIME_STEP;
        planets[i].vy += ay * TIME_STEP;
    }

    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }
}

int main() {
    Planet planets[NUM_PLANETS] = {
        {"Earth", 5.972e24, 0, 0, 0, 0},      // Earth at origin
        {"Mars", 6.4171e23, 2.279e11, 0, 0, 24000}, // Mars positioned at 227.9 million km from Earth
        {"Venus", 4.8675e24, -1.082e11, 0, 0, -35000} // Venus positioned at -108.2 million km
    };

    printf("Initial state:\n");
    print_planets(planets, NUM_PLANETS);

    int num_iterations = 100; // Number of time steps to simulate
    for (int step = 0; step < num_iterations; step++) {
        update_positions(planets, NUM_PLANETS);
        printf("After %d seconds:\n", (step + 1) * TIME_STEP);
        print_planets(planets, NUM_PLANETS);
        // Sleep to observe changes (uncomment if you want pauses in output)
        // usleep(500000); // Sleep for 0.5 seconds 
    }

    return 0;
}