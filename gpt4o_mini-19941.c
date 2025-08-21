//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265

// Structure to hold planet data
typedef struct {
    char name[20];
    double distance;   // distance from the sun in million km
    double diameter;    // diameter in km
    double orbitalSpeed;  // in km/s
    double angle;      // for simulation purposes
} Planet;

// Declare planets
Planet planets[NUM_PLANETS] = {
    {"Mercury", 57.91, 4879, 47.87, 0.0},
    {"Venus", 108.21, 12104, 35.02, 0.0},
    {"Earth", 149.60, 12742, 29.78, 0.0},
    {"Mars", 227.92, 6779, 24.07, 0.0},
    {"Jupiter", 778.57, 139820, 13.07, 0.0},
    {"Saturn", 1433.53, 116460, 9.69, 0.0},
    {"Uranus", 2872.46, 50724, 6.81, 0.0},
    {"Neptune", 4497.07, 49244, 5.43, 0.0}
};

// Function to update the angle for each planet
void updatePlanetPositions() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].orbitalSpeed * (1.0 / 60.0); // Update angle based on speed (for 1 minute)
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Reset angle after completing a full circle
        }
    }
}

// Function to print the positions of the planets
void printPlanetPositions() {
    printf("\nCurrent positions of planets:\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle * PI / 180.0);
        double y = planets[i].distance * sin(planets[i].angle * PI / 180.0);
        printf("%s: Distance from Sun: %.2f million km, Position: (%.2f, %.2f)\n",
               planets[i].name, planets[i].distance, x, y);
    }
    printf("-------------------------------------------------\n");
}

int main() {
    printf("Welcome to the Solar System Simulation!\n");
    
    // Simulation loop
    for (int i = 0; i < 144; i++) { // Simulate for 144 minutes
        updatePlanetPositions();
        printPlanetPositions();
        sleep(1); // Sleep for 1 second to simulate real-time update
    }

    printf("Simulation ended. Thank you for participating!\n");
    return 0;
}