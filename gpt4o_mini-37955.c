//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 10.0
#define PLANET_DISTANCE_INCREMENT 30.0
#define TIME_STEP 0.05

typedef struct {
    const char *name;
    double distance;
    double radius;
    double orbitSpeed; // in radians per second
    double angle;      // current angle in its orbit
} Planet;

void initSolarSystem(Planet planets[]) {
    planets[0] = (Planet){"Mercury", PLANET_DISTANCE_INCREMENT * 1, 2.0, 4.74, 0.0};
    planets[1] = (Planet){"Venus", PLANET_DISTANCE_INCREMENT * 1.5, 4.0, 3.50, 0.0};
    planets[2] = (Planet){"Earth", PLANET_DISTANCE_INCREMENT * 2, 4.5, 2.98, 0.0};
    planets[3] = (Planet){"Mars", PLANET_DISTANCE_INCREMENT * 2.5, 3.0, 2.41, 0.0};
    planets[4] = (Planet){"Jupiter", PLANET_DISTANCE_INCREMENT * 4, 8.0, 1.31, 0.0};
    planets[5] = (Planet){"Saturn", PLANET_DISTANCE_INCREMENT * 5, 7.0, 0.97, 0.0};
    planets[6] = (Planet){"Uranus", PLANET_DISTANCE_INCREMENT * 6, 6.0, 0.68, 0.0};
    planets[7] = (Planet){"Neptune", PLANET_DISTANCE_INCREMENT * 7, 5.5, 0.54, 0.0};
}

void updatePlanets(Planet planets[], double timeStep) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].orbitSpeed * timeStep;
    }
}

void renderSystem(Planet planets[]) {
    printf("\n%-10s %-10s %-10s %-10s\n", "Name", "Distance", "Angle", "Radius");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%-10s %-10.2f %-10.2f %-10.2f\n", 
               planets[i].name, 
               planets[i].distance,
               planets[i].angle,
               planets[i].radius);
    }
}

void renderOrbit(double angle, double distance, double radius) {
    double x = distance * cos(angle);
    double y = distance * sin(angle);
    printf("Planet at x: %.2f, y: %.2f, with radius: %.2f\n", x, y, radius);
}

int main() {
    Planet planets[NUM_PLANETS];
    initSolarSystem(planets);
    time_t start_time = time(NULL);
    
    printf("Solar System Simulation\n");
    
    while(1) {
        updatePlanets(planets, TIME_STEP);
        renderSystem(planets);
        
        for (int i = 0; i < NUM_PLANETS; i++) {
            renderOrbit(planets[i].angle, planets[i].distance, planets[i].radius);
        }
        
        // Delay for a bit to imitate time passage (simple sleep, no extra libraries)
        usleep(200000); // sleeps for 0.2 seconds

        // Optional: update simulation based on time elapsed
        if (difftime(time(NULL), start_time) > 60) {
            printf("\nOne minute of simulation has passed!\n");
            break; // End simulation after 1 minute for demo purposes
        }
    }
    
    return 0;
}