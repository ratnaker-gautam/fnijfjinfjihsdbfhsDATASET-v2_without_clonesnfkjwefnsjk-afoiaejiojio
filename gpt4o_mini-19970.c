//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: curious
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265358979323846

typedef struct {
    const char *name;
    double distance;  // distance from the sun in astronomical units (AU)
    double orbitalPeriod; // orbital period in Earth years
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.39, 0.24},
    {"Venus", 0.72, 0.615},
    {"Earth", 1.0, 1.0},
    {"Mars", 1.52, 1.88},
    {"Jupiter", 5.20, 11.86},
    {"Saturn", 9.58, 29.46},
    {"Uranus", 19.22, 84.01},
    {"Neptune", 30.07, 164.79},
};

void displaySolarSystem(double time) {
    printf("\nTime: %.2f years\n", time);
    printf("--------------------------------------------------\n");
    printf("Planet           | Position (x, y)\n");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        Planet p = planets[i];
        double angle = 2 * PI * (time / p.orbitalPeriod);
        double xPos = p.distance * cos(angle);
        double yPos = p.distance * sin(angle);
        
        printf("%-15s | (%.2f, %.2f)\n", p.name, xPos, yPos);
    }
    
    printf("--------------------------------------------------\n");
}

int main() {
    double time = 0.0; // Start time in years
    const double timeIncrement = 0.1; // Increment time by 0.1 years
    
    while (time <= 10.0) { // Simulate for 10 years
        displaySolarSystem(time);
        time += timeIncrement;
        sleep(1); // Pause for 1 second to simulate time progression
    }

    return 0;
}