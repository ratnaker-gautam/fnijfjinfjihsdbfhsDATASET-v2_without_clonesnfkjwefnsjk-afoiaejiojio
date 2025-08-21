//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 696340.0       // in km
#define GRAVITY 6.67430e-11       // m^3 kg^-1 s^-2

typedef struct {
    char name[20];
    double mass;                 // in kg
    double distance;             // from the sun in km
    double radius;               // in km
    double x, y;                 // position in 2D space
    double velocity_x, velocity_y; // velocity components
} Planet;

Planet solar_system[NUM_PLANETS] = {
    {"Mercury", 3.3011e23, 57909176.0, 2439.7, 0, 0, 0, 47.87},
    {"Venus", 4.8675e24, 108208000.0, 6051.8, 0, 0, -35.02, 0},
    {"Earth", 5.97219e24, 149598262.0, 6371.0, 0, 0, 29.78, 0},
    {"Mars", 6.4171e23, 227943824.0, 3389.5, 0, 0, 24.077, 0},
    {"Jupiter", 1.8982e27, 778340821.0, 69911.0, 0, 0, 13.07, 0},
    {"Saturn", 5.6834e26, 1426666422.0, 58232.0, 0, 0, 9.69, 0},
    {"Uranus", 8.6810e25, 2870658186.0, 25362.0, 0, 0, 6.81, 0},
    {"Neptune", 1.02413e26, 4498396441.0, 24622.0, 0, 0, 5.43, 0},
};

void init_positions() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        solar_system[i].x = solar_system[i].distance;
        solar_system[i].y = 0.0;
    }
}

void update_positions(double time_step) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        solar_system[i].x += solar_system[i].velocity_x * time_step;
        solar_system[i].y += solar_system[i].velocity_y * time_step;
    }
}

void display_solar_system() {
    printf("\nSolar System Simulation:\n");
    printf("-------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (X: %.2f km, Y: %.2f km) - Mass: %.2e kg, Radius: %.2f km\n",
               solar_system[i].name, solar_system[i].x, solar_system[i].y, 
               solar_system[i].mass, solar_system[i].radius);
    }
    printf("-------------------------\n");
}

void simulate_gravitational_effects(double time_step) {
    double force, ax, ay;
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = solar_system[j].x - solar_system[i].x;
                double dy = solar_system[j].y - solar_system[i].y;
                double distance_squared = dx * dx + dy * dy;
                if (distance_squared > 0) {
                    force = (GRAVITY * solar_system[i].mass * solar_system[j].mass) / distance_squared;
                    ax = force / solar_system[i].mass * (dx / sqrt(distance_squared));
                    ay = force / solar_system[i].mass * (dy / sqrt(distance_squared));
                    solar_system[i].velocity_x += ax * time_step;
                    solar_system[i].velocity_y += ay * time_step;
                }
            }
        }
    }
}

int main() {
    double time_step = 3600; // 1 hour in seconds
    int hours_to_simulate = 24; // simulate for 24 hours

    init_positions();
    
    for (int hour = 0; hour < hours_to_simulate; hour++) {
        display_solar_system();
        simulate_gravitational_effects(time_step);
        update_positions(time_step);
        sleep(1); // delay to visualize
    }

    return 0;
}