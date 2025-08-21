//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define some constants for our space adventure
#define GRAVITY_CONSTANT 6.67430e-11  // It's the universal law! Keep your distance.
#define EARTH_MASS 5.972e24           // That's a heavy world
#define MOON_MASS 7.348e22             // Did you see what I did there? A 'moon' of mass!
#define DISTANCE_EARTH_MOON 384400000  // Roughly the length of a long-distance relationship

// Structs to represent our heavenly bodies
typedef struct {
    char name[20];
    double mass;   // in kilograms
    double distance; // in meters from the center of the other body
} Planet;

// Function to calculate gravitational force
double calculate_gravity(Planet a, Planet b) {
    double force = GRAVITY_CONSTANT * (a.mass * b.mass) / (b.distance * b.distance);
    return force;
}

// Function to simulate gravity for a given period
void simulate_gravity(Planet a, Planet b, int time_period) {
    double total_force;

    // Start off our simulation with silly humor
    printf("Welcome to the Gravity Simulation featuring %s and %s!\n", a.name, b.name);
    printf("Let's see if they can keep it together for %d seconds!\n", time_period);
    
    // Start the simulation loop
    for (int t = 0; t <= time_period; t++) {
        total_force = calculate_gravity(a, b);
        printf("At time %d seconds, ", t);
        printf("%s feels a gravitational pull of %.2e N from %s.\n", a.name, total_force, b.name);
        
        if (total_force < 0.0) {
            printf("Oops! It seems like they are having issues... maybe a breakup is on the horizon?\n");
        }

        // Rope in our silly little matter
        if (t % 30 == 0 && t != 0) {
            printf("Time for a coffee break! Grab a space latte!\n");
        }

        // Changing the distance every 10 seconds to simulate their occasional drama
        if (t % 10 == 0) {
            b.distance += 100000; // Distancing ourselves
            printf("%s has moved a little further away to reflect on life.\n", b.name);
        }
    }

    printf("Simulation ended. Remember, sometimes love is all about gravitational pulls and the occasional distance!\n");
}

int main() {
    // Create our planets
    Planet earth = {"Earth", EARTH_MASS, DISTANCE_EARTH_MOON};
    Planet moon = {"Moon", MOON_MASS, DISTANCE_EARTH_MOON};

    // Randomize the time period for a fun twist!
    srand(time(0));
    int time_period = rand() % 60 + 5; // Between 5 to 60 seconds

    // Call our simulation
    simulate_gravity(earth, moon, time_period);
    
    return 0;
}