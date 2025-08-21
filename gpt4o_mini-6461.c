//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: funny
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define G 9.81 // The universal gravitational constant (in m/s^2)
#define MAX_PLANETS 10
#define MAX_NAME_LENGTH 20

// Planet structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    double mass; // in kilograms
    double distance; // from Earth in kilometers
    double gravity; // gravity on the surface in m/s²
} Planet;

// Function declarations
void simulateGravity(Planet p);
void generatePlanets(Planet planets[], int num);
void displayPlanets(Planet planets[], int num);
void calculateGravity(Planet *p);

int main() {
    srand(time(0)); // Initialize random seed
    Planet planets[MAX_PLANETS];

    int numPlanets = rand() % (MAX_PLANETS - 1) + 1; // Generate 1 to MAX_PLANETS
    generatePlanets(planets, numPlanets);

    printf("Welcome to the Wacky Planet Gravity Simulator!\n");
    displayPlanets(planets, numPlanets);

    for (int i = 0; i < numPlanets; i++) {
        printf("\nAnalyzing the gravity on planet %s...\n", planets[i].name);
        simulateGravity(planets[i]);
    }
    
    printf("\nEnd of simulation! Remember, whether you're on a planet or just in your backyard, gravity always knows how to bring you back down to reality!\n");
    return 0;
}

void generatePlanets(Planet planets[], int num) {
    const char *names[] = {
        "Flubber", "Giggleton", "Bloataria", "Chucklehead", "WobbleWorld",
        "SnickerLand", "GuffawGalaxy", "Laughterville", "Joketopia", "Giggleburg"
    };

    for (int i = 0; i < num; i++) {
        snprintf(planets[i].name, MAX_NAME_LENGTH, "%s", names[rand() % 10]);
        planets[i].mass = (rand() % 1000 + 1) * 1e24; // Mass between 1e24 and 1e27 kg
        planets[i].distance = rand() % 1000 + 1; // Distance between 1 and 1000 km from Earth
        calculateGravity(&planets[i]);
    }
}

void displayPlanets(Planet planets[], int num) {
    printf("Here are the planets swirling around in our simulation:\n");
    for (int i = 0; i < num; i++) {
        printf("Planet %s has a mass of %.2e kg and is %.2f km away from Earth.\n",
               planets[i].name, planets[i].mass, planets[i].distance);
    }
}

void calculateGravity(Planet *p) {
    // Gravity calculation g = G * (mass / distance^2)
    double distanceInMeters = p->distance * 1000; // convert km to meters
    p->gravity = G * (p->mass / (distanceInMeters * distanceInMeters));
}

void simulateGravity(Planet p) {
    if (p.gravity < 0) {
        printf("Oops! Looks like gravity tried to do a sneaky backflip on planet %s and ended up in negative territory! Gravity on this planet is a flat %.2f m/s². Better bounce around or float away!\n", p.name, p.gravity);
    } else if (p.gravity < 1) {
        printf("On planet %s, gravity is also low, sitting at %.2f m/s²! At this rate, you might just feel as light as a feather! Don't forget to wear a belt though, or you'll just elevate into the sky!\n", p.name, p.gravity);
    } else {
        printf("Planet %s has a gravity of %.2f m/s², which is quite solid—a real heavyweight! Hope you're ready for a workout if you plan on taking a stroll!\n", p.name, p.gravity);
    }
}