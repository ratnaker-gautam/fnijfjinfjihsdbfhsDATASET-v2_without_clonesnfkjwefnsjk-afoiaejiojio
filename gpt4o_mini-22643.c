//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define MAX_ORBIT_RADIUS 10.0
#define TIME_STEP 0.1

typedef struct {
    char name[20];
    double distance; // distance from the sun
    double speed;    // orbital speed
    double angle;    // current angle in orbit
} Planet;

void initialize_planets(Planet planets[]) {
    // Initialize planets with names, distance, speed, and initial angle
    const char *names[NUM_PLANETS] = {
        "Mercury", "Venus", "Earth", "Mars", 
        "Jupiter", "Saturn", "Uranus", "Neptune"
    };
    
    double distances[NUM_PLANETS] = {
        0.39, 0.72, 1.00, 1.52, 
        5.20, 9.58, 19.22, 30.05
    };
    
    double speeds[NUM_PLANETS] = {
        47.87, 35.02, 29.78, 24.07, 
        13.07, 9.69, 6.81, 5.43
    };
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].distance = distances[i];
        planets[i].speed = speeds[i];
        planets[i].angle = 0.0; // Start angle
    }
}

void update_planets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update angle based on speed and time step
        planets[i].angle += (planets[i].speed / MAX_ORBIT_RADIUS) * TIME_STEP;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Keep angle in [0, 360)
        }
    }
}

void draw_solar_system(const Planet planets[]) {
    system("clear"); // Clear console (works on Linux)

    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle * M_PI / 180.0);
        double y = planets[i].distance * sin(planets[i].angle * M_PI / 180.0);
        printf("%-10s: (%5.2f, %5.2f)\n", planets[i].name, x, y);
    }

    printf("\nPress CTRL+C to exit.\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    while (1) {
        update_planets(planets);
        draw_solar_system(planets);
        usleep(100000); // Sleep for 100 milliseconds
    }

    return 0;
}