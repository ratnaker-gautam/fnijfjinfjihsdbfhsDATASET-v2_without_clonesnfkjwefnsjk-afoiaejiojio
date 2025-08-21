//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h> // For sleep function
#include <stdbool.h>

#define G 6.67430e-11 // Gravitational constant
#define SUN_MASS 1.989e30 // Mass of the Sun (kg)

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    double mass;
} Planet;

void initialize_planet(Planet *p, double mass, double x, double y, double vx, double vy) {
    p->mass = mass;
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

void update_planet_position(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

void apply_gravity(Planet *p, double sun_x, double sun_y, double dt) {
    double distX = sun_x - p->x;
    double distY = sun_y - p->y;
    double distance = sqrt(distX * distX + distY * distY);
    double force = (G * SUN_MASS * p->mass) / (distance * distance);
    double ax = force * (distX / distance) / p->mass;
    double ay = force * (distY / distance) / p->mass;

    // Update planet velocity
    p->vx += ax * dt;
    p->vy += ay * dt;
}

void print_planet_positions(Planet planets[], int count) {
    printf("\033[H\033[J"); // Clear the terminal
    printf("Planet positions:\n");
    
    for (int i = 0; i < count; i++) {
        printf("Planet %d: (%.2f, %.2f) with velocity (%.2f, %.2f)\n", 
               i+1, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

int main() {
    int num_planets = 3;
    double dt = 3600; // Time step of 1 hour

    Planet planets[num_planets];
    initialize_planet(&planets[0], 5.972e24, 1.496e11, 0, 0, 29780); // Earth
    initialize_planet(&planets[1], 7.348e22, 1.496e11 + 384400000, 0, 0, 29780 + 1022); // Moon
    initialize_planet(&planets[2], 6.4171e23, 2.279e11, 0, 0, 24077); // Mars

    double sun_x = 0;
    double sun_y = 0;

    printf("Welcome to the Planet Gravity Simulation!\n");
    printf("Let's explore the cosmos!\n\n");

    for (int t = 0; t < 100; t++) {
        for (int i = 0; i < num_planets; i++) {
            apply_gravity(&planets[i], sun_x, sun_y, dt);
            update_planet_position(&planets[i], dt);
        }
        
        print_planet_positions(planets, num_planets);
        sleep(1); // Wait for 1 second before the next update
    }

    printf("Simulation finished! Thanks for joining!\n");
    return 0;
}