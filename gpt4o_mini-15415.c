//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11  // Gravitational constant

typedef struct {
    double mass;      // Mass of the planet in kilograms
    double x;         // X position of the planet in meters
    double y;         // Y position of the planet in meters
    double vx;        // Velocity in the X direction in meters/second
    double vy;        // Velocity in the Y direction in meters/second
} Planet;

void calculate_gravitational_force(Planet *p1, Planet *p2, double *fx, double *fy) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) {
        *fx = 0;
        *fy = 0;
        return;
    }
    
    double force = (G * p1->mass * p2->mass) / (distance * distance);
    
    *fx = (force * dx) / distance;
    *fy = (force * dy) / distance;
}

void update_velocity(Planet *p, double ax, double ay, double dt) {
    p->vx += ax * dt;
    p->vy += ay * dt;
}

void update_position(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

void display_planet_state(Planet *p) {
    printf("Planet Mass: %.2e kg, Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n", 
            p->mass, p->x, p->y, p->vx, p->vy);
}

int main() {
    Planet planet1, planet2;
    double dt = 1.0;  // Time step in seconds
    int steps;

    // Input for the first planet
    printf("Enter mass of Planet 1 (kg): ");
    scanf("%lf", &planet1.mass);
    printf("Enter initial x position of Planet 1 (m): ");
    scanf("%lf", &planet1.x);
    printf("Enter initial y position of Planet 1 (m): ");
    scanf("%lf", &planet1.y);
    printf("Enter initial vx of Planet 1 (m/s): ");
    scanf("%lf", &planet1.vx);
    printf("Enter initial vy of Planet 1 (m/s): ");
    scanf("%lf", &planet1.vy);

    // Input for the second planet
    printf("Enter mass of Planet 2 (kg): ");
    scanf("%lf", &planet2.mass);
    printf("Enter initial x position of Planet 2 (m): ");
    scanf("%lf", &planet2.x);
    printf("Enter initial y position of Planet 2 (m): ");
    scanf("%lf", &planet2.y);
    printf("Enter initial vx of Planet 2 (m/s): ");
    scanf("%lf", &planet2.vx);
    printf("Enter initial vy of Planet 2 (m/s): ");
    scanf("%lf", &planet2.vy);
    
    // Input for the number of simulation steps
    printf("Enter number of simulation steps: ");
    scanf("%d", &steps);

    for (int step = 0; step < steps; step++) {
        double fx = 0.0, fy = 0.0;
        
        // Calculate gravitational force between the planets
        calculate_gravitational_force(&planet1, &planet2, &fx, &fy);
        
        // Update the velocity of planet1 based on the force exerted by planet2
        double ax1 = fx / planet1.mass;
        double ay1 = fy / planet1.mass;
        update_velocity(&planet1, ax1, ay1, dt);
        
        // Update the velocity of planet2 based on the force exerted by planet1
        double fx2 = -fx;  // Gravity is mutual
        double fy2 = -fy;  // Gravity is mutual
        double ax2 = fx2 / planet2.mass;
        double ay2 = fy2 / planet2.mass;
        update_velocity(&planet2, ax2, ay2, dt);
        
        // Update positions of both planets
        update_position(&planet1, dt);
        update_position(&planet2, dt);
        
        // Display the state of both planets
        printf("Step %d:\n", step + 1);
        display_planet_state(&planet1);
        display_planet_state(&planet2);
        printf("\n");
    }
    
    return 0;
}