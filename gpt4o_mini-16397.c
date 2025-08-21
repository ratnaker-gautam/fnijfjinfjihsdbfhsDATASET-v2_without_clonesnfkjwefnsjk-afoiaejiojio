//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // gravitational constant
#define TIME_STEP 0.1 // time increment for simulation
#define MAX_PLANETS 10
#define SPACE_SIZE 100.0 // The edge length of the space

typedef struct {
    double mass;     // Mass of the planet in kilograms
    double x, y;     // Position of the planet
    double vx, vy;   // Velocity of the planet
} Planet;

Planet planets[MAX_PLANETS];
int planet_count = 0;

void add_planet(double mass, double x, double y, double vx, double vy) {
    if (planet_count < MAX_PLANETS) {
        planets[planet_count].mass = mass;
        planets[planet_count].x = x;
        planets[planet_count].y = y;
        planets[planet_count].vx = vx;
        planets[planet_count].vy = vy;
        planet_count++;
    } else {
        printf("Maximum number of planets reached!\n");
    }
}

void calculate_gravity() {
    for (int i = 0; i < planet_count; i++) {
        for (int j = 0; j < planet_count; j++) {
            if (i != j) {
                // Calculate the distance between planets
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                
                // Avoid division by zero
                if (distance > 0) {
                    double force = G * planets[i].mass * planets[j].mass / (distance * distance);
                    double ax = force * dx / (distance * planets[i].mass);
                    double ay = force * dy / (distance * planets[i].mass);
                    
                    // Update velocities
                    planets[i].vx += ax * TIME_STEP;
                    planets[i].vy += ay * TIME_STEP;
                }
            }
        }
    }
}

void update_positions() {
    for (int i = 0; i < planet_count; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;

        // Wrap around space (toroidal space)
        if (planets[i].x > SPACE_SIZE) planets[i].x -= SPACE_SIZE;
        if (planets[i].y > SPACE_SIZE) planets[i].y -= SPACE_SIZE;
        if (planets[i].x < 0) planets[i].x += SPACE_SIZE;
        if (planets[i].y < 0) planets[i].y += SPACE_SIZE;
    }
}

void print_planets() {
    for (int i = 0; i < planet_count; i++) {
        printf("Planet %d -> Mass: %.2e kg, Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
               i + 1,
               planets[i].mass,
               planets[i].x,
               planets[i].y,
               planets[i].vx,
               planets[i].vy);
    }
}

int main() {
    // Adding planets with mass, initial positions and velocities
    add_planet(5.972e24, 30.0, 50.0, 0.0, 10.0); // Earth-like
    add_planet(7.348e22, 26.0, 48.0, 0.0, 8.0);  // Moon-like
    add_planet(1.989e30, 50.0, 30.0, 0.0, -5.0);  // Sun-like

    printf("Starting planet simulation...\n\n");

    for (int step = 0; step < 100; step++) { // 100 time steps
        printf("Step %d:\n", step);
        calculate_gravity();
        update_positions();
        print_planets();
        
        printf("\n");
        usleep(500000); // Sleep for half a second to control execution speed
    }
    
    return 0;
}