//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define MAX_PLANETS 10
#define SIMULATIONS 100
#define TIME_STEP 3600 // seconds

typedef struct {
    char name[30];
    double mass; // in kg
    double position[3]; // x, y, z coordinates
    double velocity[3]; // 3D velocity components
} Planet;

void initialize_planets(Planet planets[], int num) {
    srand(time(NULL));
    for (int i = 0; i < num; i++) {
        planets[i].mass = (rand() % 20 + 1) * 1e24; // random mass between 1e24 kg to 20e24 kg
        snprintf(planets[i].name, sizeof(planets[i].name), "Planet%d", i + 1);
        planets[i].position[0] = rand() % 1000 - 500; // x position
        planets[i].position[1] = rand() % 1000 - 500; // y position
        planets[i].position[2] = rand() % 1000 - 500; // z position
        planets[i].velocity[0] = ((rand() % 200) - 100) * 1e3; // random velocity x
        planets[i].velocity[1] = ((rand() % 200) - 100) * 1e3; // random velocity y
        planets[i].velocity[2] = ((rand() % 200) - 100) * 1e3; // random velocity z
    }
}

void update_gravity(Planet *planets, int num, double time_step) {
    double delta_x, delta_y, delta_z, distance, force, fx, fy, fz;
    
    for (int i = 0; i < num; i++) {
        for (int j = 0; j < num; j++) {
            if (i != j) {
                delta_x = planets[j].position[0] - planets[i].position[0];
                delta_y = planets[j].position[1] - planets[i].position[1];
                delta_z = planets[j].position[2] - planets[i].position[2];
                distance = sqrt(delta_x * delta_x + delta_y * delta_y + delta_z * delta_z);
                
                if (distance == 0) continue; // avoid singularity
                
                force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                fx = force * (delta_x / distance);
                fy = force * (delta_y / distance);
                fz = force * (delta_z / distance);
                
                planets[i].velocity[0] += fx / planets[i].mass * time_step;
                planets[i].velocity[1] += fy / planets[i].mass * time_step;
                planets[i].velocity[2] += fz / planets[i].mass * time_step;
            }
        }
        
        // Update position based on velocity
        planets[i].position[0] += planets[i].velocity[0] * time_step;
        planets[i].position[1] += planets[i].velocity[1] * time_step;
        planets[i].position[2] += planets[i].velocity[2] * time_step;
    }
}

void print_planets(Planet planets[], int num) {
    for (int i = 0; i < num; i++) {
        printf("Name: %s\n", planets[i].name);
        printf("Mass: %.2e kg\n", planets[i].mass);
        printf("Position: (%.2f, %.2f, %.2f)\n", planets[i].position[0], planets[i].position[1], planets[i].position[2]);
        printf("Velocity: (%.2f, %.2f, %.2f)\n\n", planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    int num_planets = 5; // You can adjust this
    
    initialize_planets(planets, num_planets);
    
    printf("Initial States of Planets:\n");
    print_planets(planets, num_planets);
    
    printf("Starting simulation...\n");
    for (int sim = 0; sim < SIMULATIONS; sim++) {
        update_gravity(planets, num_planets, TIME_STEP);
        printf("After simulation step %d:\n", sim + 1);
        print_planets(planets, num_planets);
    }
    
    return 0;
}