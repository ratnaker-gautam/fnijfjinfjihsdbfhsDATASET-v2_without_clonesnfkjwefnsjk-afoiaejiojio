//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational Constant
#define DAY 24*60*60 // 24 hours
#define YEAR 365.25 // 365.25 days

// Define the initial conditions of the solar system
struct planet {
    char name[20];
    double mass;
    double x, y, z;
    double vx, vy, vz;
};

void advance(struct planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            if (i!= j) {
                // Calculate the gravitational force between two planets
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double f = G * planets[i].mass * planets[j].mass / (r*r);
                
                // Update the acceleration of planet i due to planet j
                planets[i].vx -= f*dx/r;
                planets[i].vy -= f*dy/r;
                planets[i].vz -= f*dz/r;
            }
        }
        
        // Update the position and velocity of planet i
        planets[i].x += planets[i].vx*dt;
        planets[i].y += planets[i].vy*dt;
        planets[i].z += planets[i].vz*dt;
    }
}

void print_planets(struct planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("%s: (%f, %f, %f) velocity: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }
}

int main() {
    // Define the planets in the solar system
    struct planet planets[] = {
        {"Sun", 1.9885e30, 0, 0, 0},
        {"Mercury", 3.303e23, 4.8805e10, 0, 0},
        {"Venus", 4.869e24, 1.082e11, 0, 0},
        {"Earth", 5.976e24, 1.495e11, 0, 0},
        {"Mars", 6.421e23, 2.279e11, 0, 0},
        {"Jupiter", 1.898e27, 5.202e11, 0, 0},
        {"Saturn", 5.683e26, 9.582e11, 0, 0},
        {"Uranus", 8.681e25, 1.783e12, 0, 0},
        {"Neptune", 1.024e26, 2.793e12, 0, 0}
    };
    int num_planets = sizeof(planets)/sizeof(planets[0]);
    
    // Simulate the solar system for one year
    double dt = DAY/365.25;
    for (int i = 0; i < 365*24; i++) {
        advance(planets, num_planets, dt);
    }
    
    // Print the final positions and velocities of the planets
    printf("Final positions and velocities:\n");
    print_planets(planets, num_planets);
    
    return 0;
}