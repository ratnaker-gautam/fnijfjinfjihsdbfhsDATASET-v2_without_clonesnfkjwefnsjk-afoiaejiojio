//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 5
#define G 6.67430e-11  // Gravitational constant
#define TIME_STEP 0.1  // Time step for simulation
#define WIDTH 1000.0   // Width of the simulation space
#define HEIGHT 1000.0  // Height of the simulation space

typedef struct {
    double x, y;  // Position
    double vx, vy; // Velocity
    double mass;   // Mass of the planet
    char name[20]; // Name of the planet
} Planet;

void initialize_planets(Planet planets[]) {
    const char *names[NUM_PLANETS] = { "Earth", "Mars", "Jupiter", "Venus", "Saturn" };
    for(int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = rand() % (int)WIDTH;
        planets[i].y = rand() % (int)HEIGHT;
        planets[i].vx = ((rand() % 200) - 100) / 100.0; // Random x velocity
        planets[i].vy = ((rand() % 200) - 100) / 100.0; // Random y velocity
        planets[i].mass = (rand() % 50 + 1) * 1e24; // Mass between 1e24 to 5e25 kg
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
    }
}

void print_planet_info(Planet planet) {
    printf("Planet: %s, Position: (%.2f, %.2f), Velocity: (%.2f, %.2f), Mass: %.2e kg\n", 
            planet.name, planet.x, planet.y, planet.vx, planet.vy, planet.mass);
}

double distance(Planet a, Planet b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

void calculate_gravitational_forces(Planet planets[]) {
    for(int i = 0; i < NUM_PLANETS; i++) {
        double fx = 0.0, fy = 0.0;
        for(int j = 0; j < NUM_PLANETS; j++) {
            if(i != j) {
                double dist = distance(planets[i], planets[j]);
                if (dist > 0) {
                    double force = (G * planets[i].mass * planets[j].mass) / (dist * dist);
                    fx += force * (planets[j].x - planets[i].x) / dist;
                    fy += force * (planets[j].y - planets[i].y) / dist;
                }
            }
        }
        planets[i].vx += fx / planets[i].mass * TIME_STEP;
        planets[i].vy += fy / planets[i].mass * TIME_STEP;
    }
}

void update_planet_positions(Planet planets[]) {
    for(int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;

        // Boundary conditions
        if(planets[i].x < 0) {
            planets[i].x = 0; planets[i].vx *= -1;
        } else if(planets[i].x > WIDTH) {
            planets[i].x = WIDTH; planets[i].vx *= -1;
        }
        
        if(planets[i].y < 0) {
            planets[i].y = 0; planets[i].vy *= -1;
        } else if(planets[i].y > HEIGHT) {
            planets[i].y = HEIGHT; planets[i].vy *= -1;
        }
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    Planet planets[NUM_PLANETS];

    initialize_planets(planets);
    
    printf("=== Planet Gravity Simulation ===\n");
    for(int i = 0; i < NUM_PLANETS; i++) {
        print_planet_info(planets[i]);
    }
    
    for(int step = 0; step < 100; step++) {
        printf("\n----- Step %d -----\n", step + 1);
        calculate_gravitational_forces(planets);
        update_planet_positions(planets);
        for(int i = 0; i < NUM_PLANETS; i++) {
            print_planet_info(planets[i]);
        }
    }
    
    printf("\n=== Simulation Ended ===\n");
    return 0;
}