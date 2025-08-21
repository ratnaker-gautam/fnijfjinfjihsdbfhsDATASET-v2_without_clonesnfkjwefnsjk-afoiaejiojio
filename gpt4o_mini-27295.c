//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1.0 // Time step in seconds
#define MAX_PLANETS 10

typedef struct {
    char name[20];
    double mass; // in kilograms
    double x, y; // position in meters
    double vx, vy; // velocity in meters per second
} Planet;

void print_planet_info(Planet *p) {
    printf("Planet: %s\n", p->name);
    printf("Mass: %.2e kg\n", p->mass);
    printf("Position: (%.2f, %.2f) m\n", p->x, p->y);
    printf("Velocity: (%.2f, %.2f) m/s\n", p->vx, p->vy);
}

double calculate_gravitational_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance_squared = dx * dx + dy * dy;

    if (distance_squared == 0) return 0; // Avoid division by zero

    return (G * p1->mass * p2->mass) / distance_squared;
}

void update_velocity(Planet *p1, Planet *p2, double dt) {
    double force = calculate_gravitational_force(p1, p2);
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);

    if (distance > 0) {
        double fx = force * (dx / distance);
        double fy = force * (dy / distance);
        p1->vx += fx / p1->mass * dt;
        p1->vy += fy / p1->mass * dt;
    }
}

void update_position(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

void simulate_gravity(Planet *planets, int num_planets, double time) {
    int steps = time / TIME_STEP;
    for (int i = 0; i < steps; i++) {
        for (int j = 0; j < num_planets; j++) {
            for (int k = j + 1; k < num_planets; k++) {
                update_velocity(&planets[j], &planets[k], TIME_STEP);
                update_velocity(&planets[k], &planets[j], TIME_STEP); // Update both velocities
            }
        }
        for (int j = 0; j < num_planets; j++) {
            update_position(&planets[j], TIME_STEP);
        }
    }
}

int main() {
    Planet planets[MAX_PLANETS] = {
        {"Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0},
        {"Moon", 7.34767309e22, 384400000.0, 0.0, 0.0, 1022.0}
    };

    int num_planets = 2;
    double simulation_time = 3600; // 1 hour in seconds

    printf("Initial States:\n");
    for (int i = 0; i < num_planets; i++) {
        print_planet_info(&planets[i]);
    }

    simulate_gravity(planets, num_planets, simulation_time);

    printf("\nAfter %.2f seconds:\n", simulation_time);
    for (int i = 0; i < num_planets; i++) {
        print_planet_info(&planets[i]);
    }

    return 0;
}