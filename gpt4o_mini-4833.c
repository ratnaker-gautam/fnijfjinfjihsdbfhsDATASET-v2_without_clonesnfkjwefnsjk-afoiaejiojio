//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_BODIES 10
#define PI 3.14159265

// Struct to represent a celestial body
typedef struct {
    char name[30];
    double distanceFromSun; // in million kilometers
    double orbitalSpeed;    // in kilometers per hour
    double angle;           // current angle in degrees
} CelestialBody;

// Function to initialize a celestial body
void initializeBody(CelestialBody *body, const char *name, double distance, double speed) {
    strncpy(body->name, name, sizeof(body->name) - 1);
    body->name[sizeof(body->name) - 1] = '\0'; // Ensure null termination
    body->distanceFromSun = distance;
    body->orbitalSpeed = speed;
    body->angle = 0.0; // Start at 0 degrees
}

// Function to simulate the movements of celestial bodies
void simulateOrbitalMotion(CelestialBody *bodies, int count, double timeInHours) {
    for (int i = 0; i < count; i++) {
        bodies[i].angle += (bodies[i].orbitalSpeed / bodies[i].distanceFromSun) * timeInHours;
        // Normalize angle to [0, 360)
        if (bodies[i].angle >= 360.0) {
            bodies[i].angle -= 360.0;
        }
    }
}

// Function to display the positions of celestial bodies
void displayBodies(CelestialBody *bodies, int count) {
    printf("\nPositions of celestial bodies:\n");
    for (int i = 0; i < count; i++) {
        printf("Body: %s | Distance: %.2f million km | Orbital Speed: %.2f km/h | Angle: %.2f degrees\n",
               bodies[i].name, bodies[i].distanceFromSun, bodies[i].orbitalSpeed, bodies[i].angle);
    }
}

int main() {
    CelestialBody bodies[MAX_BODIES];
    int count = 0;

    // Initialize celestial bodies
    initializeBody(&bodies[count++], "Mercury", 57.91, 47.87);
    initializeBody(&bodies[count++], "Venus", 108.2, 35.02);
    initializeBody(&bodies[count++], "Earth", 149.6, 29.78);
    initializeBody(&bodies[count++], "Mars", 227.9, 24.07);
    initializeBody(&bodies[count++], "Jupiter", 778.5, 13.07);
    initializeBody(&bodies[count++], "Saturn", 1427, 9.69);
    initializeBody(&bodies[count++], "Uranus", 2871, 6.81);
    initializeBody(&bodies[count++], "Neptune", 4497.1, 5.43);
    
    double time;
    printf("Enter simulation time in hours (positive number): ");
    
    // Input validation
    while (1) {
        if (scanf("%lf", &time) != 1 || time <= 0) {
            printf("Invalid input. Please enter a positive number: ");
            while(getchar() != '\n'); // Clear invalid input
        } else {
            break;
        }
    }

    simulateOrbitalMotion(bodies, count, time);
    displayBodies(bodies, count);

    return 0;
}