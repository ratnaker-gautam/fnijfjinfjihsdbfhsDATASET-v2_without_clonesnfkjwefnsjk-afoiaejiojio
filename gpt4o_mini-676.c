//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIM_DURATION 100000 // Duration of simulation in milliseconds
#define TIME_STEP 100 // Time step for each simulation update in milliseconds
#define ORBIT_RADIUS_FACTOR 20 // Factor to scale orbit radius for display

typedef struct {
    char* name;
    double distance; // Distance from the sun in arbitrary units
    double angle; // Angle in degrees for circular orbit
    double speed; // Speed in degrees per time step
} Planet;

void initialize_planets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 0.39 * ORBIT_RADIUS_FACTOR, 0.0, 4.74}; // Mercury
    planets[1] = (Planet){"Venus", 0.72 * ORBIT_RADIUS_FACTOR, 0.0, 3.50};   // Venus
    planets[2] = (Planet){"Earth", 1.00 * ORBIT_RADIUS_FACTOR, 0.0, 2.99};   // Earth
    planets[3] = (Planet){"Mars", 1.52 * ORBIT_RADIUS_FACTOR, 0.0, 2.41};    // Mars
    planets[4] = (Planet){"Jupiter", 5.20 * ORBIT_RADIUS_FACTOR, 0.0, 1.31};  // Jupiter
    planets[5] = (Planet){"Saturn", 9.58 * ORBIT_RADIUS_FACTOR, 0.0, 0.97};   // Saturn
    planets[6] = (Planet){"Uranus", 19.22 * ORBIT_RADIUS_FACTOR, 0.0, 0.68};  // Uranus
    planets[7] = (Planet){"Neptune", 30.05 * ORBIT_RADIUS_FACTOR, 0.0, 0.54}; // Neptune
}

void update_positions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle >= 360) {
            planets[i].angle -= 360;
        }
    }
}

void display_solar_system(Planet planets[]) {
    printf("\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle * M_PI / 180.0);
        double y = planets[i].distance * sin(planets[i].angle * M_PI / 180.0);
        
        printf("%s is at (%.2f, %.2f)\n", planets[i].name, x, y);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    
    for (int time = 0; time < SIM_DURATION; time += TIME_STEP) {
        update_positions(planets);
        display_solar_system(planets);
        usleep(TIME_STEP * 1000); // pause for a while
    }
    
    return 0;
}