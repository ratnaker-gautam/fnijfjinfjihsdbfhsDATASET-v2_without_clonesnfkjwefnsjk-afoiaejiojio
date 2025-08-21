//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define MAX_PLANETS 10
#define MAX_TIME_STEPS 10000
#define TIME_INCREMENT 0.01

typedef struct {
    char name[20];
    double mass; // in kg
    double position[3]; // x, y, z in meters
    double velocity[3]; // vx, vy, vz in m/s
} Planet;

Planet planets[MAX_PLANETS];
int planet_count = 0;

void add_planet(const char* name, double mass, double x, double y, double z, double vx, double vy, double vz) {
    if (planet_count >= MAX_PLANETS) {
        printf("Maximum planet limit reached.\n");
        return;
    }
    strncpy(planets[planet_count].name, name, 20);
    planets[planet_count].mass = mass;
    planets[planet_count].position[0] = x;
    planets[planet_count].position[1] = y;
    planets[planet_count].position[2] = z;
    planets[planet_count].velocity[0] = vx;
    planets[planet_count].velocity[1] = vy;
    planets[planet_count].velocity[2] = vz;
    planet_count++;
}

void calculate_gravity() {
    for (int i = 0; i < planet_count; i++) {
        for (int j = 0; j < planet_count; j++) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double dz = planets[j].position[2] - planets[i].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                if (distance != 0) {
                    double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                    double ax = force * dx / (distance * planets[i].mass);
                    double ay = force * dy / (distance * planets[i].mass);
                    double az = force * dz / (distance * planets[i].mass);
                    planets[i].velocity[0] += ax * TIME_INCREMENT;
                    planets[i].velocity[1] += ay * TIME_INCREMENT;
                    planets[i].velocity[2] += az * TIME_INCREMENT;
                }
            }
        }
    }
}

void update_positions() {
    for (int i = 0; i < planet_count; i++) {
        planets[i].position[0] += planets[i].velocity[0] * TIME_INCREMENT;
        planets[i].position[1] += planets[i].velocity[1] * TIME_INCREMENT;
        planets[i].position[2] += planets[i].velocity[2] * TIME_INCREMENT;
    }
}

void print_planets() {
    printf("Planet Status:\n");
    for (int i = 0; i < planet_count; i++) {
        printf("Name: %s, Mass: %.2e kg, Position: (%.2f, %.2f, %.2f), Velocity: (%.2f, %.2f, %.2f)\n",
            planets[i].name, planets[i].mass, 
            planets[i].position[0], planets[i].position[1], planets[i].position[2],
            planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
}

int main() {
    add_planet("Earth", 5.972e24, 0, 0, 0, 0, 0, 0);
    add_planet("Moon", 7.34767309e22, 384400000, 0, 0, 0, 1.022, 0); // Simplified orbit
    add_planet("Mars", 6.4171e23, 227940000000, 0, 0, 0, 24.077, 0);

    for (int t = 0; t < MAX_TIME_STEPS; t++) {
        calculate_gravity();
        update_positions();
        if (t % 100 == 0) { // Print every 100 steps
            print_planets();
        }
    }

    return 0;
}