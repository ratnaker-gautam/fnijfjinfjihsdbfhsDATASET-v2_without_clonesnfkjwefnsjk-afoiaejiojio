//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define TIME_STEP 0.1
#define GRAVITY_CONSTANT 6.67430e-11

typedef struct {
    char name[20];
    double mass;          // in kg
    double radius;        // in m
    double position[3];   // x, y, z coordinates in meters
    double velocity[3];   // velocity components in m/s
} Planet;

void initialize_planets(Planet planets[]);
void update_positions(Planet planets[]);
void print_positions(Planet planets[]);
double calculate_distance(Planet a, Planet b);
void update_velocities(Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    
    for (int i = 0; i < 100; i++) {  // simulate for 100 time steps
        update_velocities(planets);
        update_positions(planets);
        print_positions(planets);
        usleep(500000);  // sleep for half a second to visualize the movement
    }
    
    return 0;
}

void initialize_planets(Planet planets[]) {
    // Defining the planets with their initial properties
    strcpy(planets[0].name, "Mercury");
    planets[0].mass = 3.3011e23;
    planets[0].radius = 2.440e6;
    planets[0].position[0] = 5.791e10;  // x position
    planets[0].position[1] = 0;          // y position
    planets[0].position[2] = 0;          // z position
    planets[0].velocity[0] = 0;          // x velocity
    planets[0].velocity[1] = 47.36e3;    // y velocity
    planets[0].velocity[2] = 0;          // z velocity

    strcpy(planets[1].name, "Venus");
    planets[1].mass = 4.8675e24;
    planets[1].radius = 6.0518e6;
    planets[1].position[0] = 1.082e11;  // x position
    planets[1].position[1] = 0;          // y position
    planets[1].position[2] = 0;          // z position
    planets[1].velocity[0] = 0;          // x velocity
    planets[1].velocity[1] = 35.02e3;    // y velocity
    planets[1].velocity[2] = 0;          // z velocity

    strcpy(planets[2].name, "Earth");
    planets[2].mass = 5.972e24;
    planets[2].radius = 6.371e6;
    planets[2].position[0] = 1.496e11;  // x position
    planets[2].position[1] = 0;          // y position
    planets[2].position[2] = 0;          // z position
    planets[2].velocity[0] = 0;          // x velocity
    planets[2].velocity[1] = 29.78e3;    // y velocity
    planets[2].velocity[2] = 0;          // z velocity

    strcpy(planets[3].name, "Mars");
    planets[3].mass = 6.4171e23;
    planets[3].radius = 3.3895e6;
    planets[3].position[0] = 2.279e11;  // x position
    planets[3].position[1] = 0;          // y position
    planets[3].position[2] = 0;          // z position
    planets[3].velocity[0] = 0;          // x velocity
    planets[3].velocity[1] = 24.077e3;   // y velocity
    planets[3].velocity[2] = 0;          // z velocity

    strcpy(planets[4].name, "Jupiter");
    planets[4].mass = 1.8982e27;
    planets[4].radius = 6.9911e7;
    planets[4].position[0] = 7.785e11;  // x position
    planets[4].position[1] = 0;          // y position
    planets[4].position[2] = 0;          // z position
    planets[4].velocity[0] = 0;          // x velocity
    planets[4].velocity[1] = 13.07e3;    // y velocity
    planets[4].velocity[2] = 0;          // z velocity

    strcpy(planets[5].name, "Saturn");
    planets[5].mass = 5.6834e26;
    planets[5].radius = 5.8232e7;
    planets[5].position[0] = 1.4335e12; // x position
    planets[5].position[1] = 0;          // y position
    planets[5].position[2] = 0;          // z position
    planets[5].velocity[0] = 0;          // x velocity
    planets[5].velocity[1] = 9.69e3;     // y velocity
    planets[5].velocity[2] = 0;          // z velocity

    strcpy(planets[6].name, "Uranus");
    planets[6].mass = 8.6810e25;
    planets[6].radius = 2.5362e7; 
    planets[6].position[0] = 2.876e12;  // x position
    planets[6].position[1] = 0;          // y position
    planets[6].position[2] = 0;          // z position
    planets[6].velocity[0] = 0;          // x velocity
    planets[6].velocity[1] = 6.81e3;     // y velocity
    planets[6].velocity[2] = 0;          // z velocity

    strcpy(planets[7].name, "Neptune");
    planets[7].mass = 1.02413e26;
    planets[7].radius = 2.4622e7; 
    planets[7].position[0] = 4.495e12;  // x position
    planets[7].position[1] = 0;          // y position
    planets[7].position[2] = 0;          // z position
    planets[7].velocity[0] = 0;          // x velocity
    planets[7].velocity[1] = 5.43e3;     // y velocity
    planets[7].velocity[2] = 0;          // z velocity
}

void update_velocities(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double total_fx = 0.0;
        double total_fy = 0.0;
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double distance = calculate_distance(planets[i], planets[j]);
                double force = (GRAVITY_CONSTANT * planets[i].mass * planets[j].mass) / (distance * distance);
                total_fx += force * (planets[j].position[0] - planets[i].position[0]) / distance;
                total_fy += force * (planets[j].position[1] - planets[i].position[1]) / distance;
            }
        }
        planets[i].velocity[0] += (total_fx / planets[i].mass) * TIME_STEP;
        planets[i].velocity[1] += (total_fy / planets[i].mass) * TIME_STEP;
    }
}

void update_positions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;
    }
}

void print_positions(Planet planets[]) {
    system("clear"); // Clear the console for visualization
    printf("Position of Planets in the Solar System:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (x: %.2e m, y: %.2e m)\n", planets[i].name, planets[i].position[0], planets[i].position[1]);
    }
}

double calculate_distance(Planet a, Planet b) {
    return sqrt(pow(b.position[0] - a.position[0], 2) +
                 pow(b.position[1] - a.position[1], 2) +
                 pow(b.position[2] - a.position[2], 2));
}