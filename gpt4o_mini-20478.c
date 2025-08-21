//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLANETS 8
#define SIM_DURATION 100 // Duration of the simulation in seconds

typedef struct {
    char name[20];
    double distanceFromSun; // in million km
    double orbitalPeriod;    // in Earth days
    double currentAngle;     // in degrees
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize the planets with their distances from the sun (in million km) and orbital periods (in Earth days)
    char *names[NUM_PLANETS] = {
        "Mercury", "Venus", "Earth", "Mars", 
        "Jupiter", "Saturn", "Uranus", "Neptune"
    };
    double distances[NUM_PLANETS] = {57.91, 108.2, 149.6, 227.9, 778.5, 1427, 2871, 4497};
    double periods[NUM_PLANETS] = {88, 225, 365.25, 687, 4333, 10759, 30688, 60182};

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].distanceFromSun = distances[i];
        planets[i].orbitalPeriod = periods[i];
        planets[i].currentAngle = 0.0; // Start angle
    }
}

void updateAngles(Planet planets[], double timeElapsed) {
    // Update the angles of the planets based on the elapsed time
    for (int i = 0; i < NUM_PLANETS; i++) {
        double angularSpeed = 360.0 / planets[i].orbitalPeriod; // degrees per day
        planets[i].currentAngle += angularSpeed * (timeElapsed / 86400.0); // Convert seconds to days

        // Keep angle within 0 to 360
        if (planets[i].currentAngle >= 360.0) {
            planets[i].currentAngle -= 360.0;
        }
    }
}

void displaySystem(Planet planets[]) {
    // Display the current state of the solar system
    printf("\nCurrent state of the Solar System:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s | Distance from Sun: %.2f million km | Angle: %.2f degrees\n",
               planets[i].name, planets[i].distanceFromSun, planets[i].currentAngle);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    time_t startTime = time(NULL);
    time_t currentTime;

    for (int elapsed = 0; elapsed <= SIM_DURATION; elapsed++) {
        currentTime = time(NULL);
        
        // Update angles based on elapsed time
        updateAngles(planets, (currentTime - startTime));
        
        // Display the state of the Solar System
        displaySystem(planets);
        
        // Sleep for a second to simulate the passage of time
        sleep(1);
    }

    return 0;
}