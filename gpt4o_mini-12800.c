//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // gravitational constant
#define TIME_STEP 1 // time increment for simulation
#define NUM_PLANETS 2
#define MAX_STR_LEN 100

typedef struct {
    char name[MAX_STR_LEN];
    double mass; // in kilograms
    double posX; // current x position
    double posY; // current y position
    double velX; // current velocity in x direction
    double velY; // current velocity in y direction
} Planet;

void update_velocity(Planet *p1, Planet *p2) {
    double dx = p2->posX - p1->posX;
    double dy = p2->posY - p1->posY;
    double distance = sqrt(dx * dx + dy * dy);
    double force = (G * p1->mass * p2->mass) / (distance * distance);
    double ax = force / p1->mass * (dx / distance);
    double ay = force / p1->mass * (dy / distance);
    p1->velX += ax * TIME_STEP;
    p1->velY += ay * TIME_STEP;

    ax = force / p2->mass * (-dx / distance);
    ay = force / p2->mass * (-dy / distance);
    p2->velX += ax * TIME_STEP;
    p2->velY += ay * TIME_STEP;
}

void update_position(Planet *p) {
    p->posX += p->velX * TIME_STEP;
    p->posY += p->velY * TIME_STEP;
}

void print_planet_info(Planet p) {
    printf("Planet: %s\n", p.name);
    printf("Mass: %.2e kg\n", p.mass);
    printf("Position: (%.2f, %.2f)\n", p.posX, p.posY);
    printf("Velocity: (%.2f, %.2f)\n\n", p.velX, p.velY);
}

int main() {
    Planet planets[NUM_PLANETS] = {
        {"Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0},
        {"Moon", 7.348e22, 384400000.0, 0.0, 0.0, 1023.0}
    };

    int i, j, steps = 100;

    for (i = 0; i < steps; i++) {
        printf("Step: %d\n", i + 1);
        for (j = 0; j < NUM_PLANETS; j++) {
            print_planet_info(planets[j]);
        }
        
        printf("Calculating gravitational interaction...\n");
        update_velocity(&planets[0], &planets[1]);

        for (j = 0; j < NUM_PLANETS; j++) {
            update_position(&planets[j]);
        }

        printf("---------------------------------------------------------\n");
        sleep(1); // pause for a second to visualize the simulation
    }

    return 0;
}