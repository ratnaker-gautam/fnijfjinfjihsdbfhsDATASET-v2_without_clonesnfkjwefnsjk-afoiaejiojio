//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: scientific
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define AU_TO_KM 149597870.7  // Astronomical Unit in kilometers
#define G 6.67430e-11         // Gravitational constant

typedef struct {
    char name[20];
    double distance; // Distance from the sun in AU
    double mass;     // Mass in kg
    double velocity; // Velocity in km/s
    double x, y;     // Cartesian coordinates
} Planet;

void initializePlanets(Planet planets[]);
void updatePosition(Planet *planet, double timeStep);
void printPositions(Planet planets[], int size);

int main() {
    Planet solarSystem[NUM_PLANETS];
    double timeStep = 3600;  // Simulating each step as 1 hour
    double totalTime = 365 * 24 * 3600; // Simulate 1 year in seconds
    int steps = totalTime / timeStep;

    initializePlanets(solarSystem);

    for(int i = 0; i < steps; i++) {
        for(int j = 0; j < NUM_PLANETS; j++) {
            updatePosition(&solarSystem[j], timeStep);
        }
        printPositions(solarSystem, NUM_PLANETS);
        usleep(50000); // Sleep for 50ms to slow down the output
    }

    return 0;
}

void initializePlanets(Planet planets[]) {
    // Define planets with distance in AU, mass in kg, and initial velocity in km/s
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 0.39; 
    planets[0].mass = 3.285e23;  
    planets[0].velocity = 47.36; 
    
    strcpy(planets[1].name, "Venus");
    planets[1].distance = 0.72; 
    planets[1].mass = 4.867e24; 
    planets[1].velocity = 35.02; 
    
    strcpy(planets[2].name, "Earth");
    planets[2].distance = 1.00; 
    planets[2].mass = 5.972e24; 
    planets[2].velocity = 29.78; 
    
    strcpy(planets[3].name, "Mars");
    planets[3].distance = 1.52; 
    planets[3].mass = 6.417e23; 
    planets[3].velocity = 24.07; 
    
    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 5.20;  
    planets[4].mass = 1.898e27; 
    planets[4].velocity = 13.07; 
    
    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 9.58;  
    planets[5].mass = 5.683e26; 
    planets[5].velocity = 9.69; 
    
    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 19.18; 
    planets[6].mass = 8.681e25; 
    planets[6].velocity = 6.81; 
    
    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 30.07; 
    planets[7].mass = 1.024e26; 
    planets[7].velocity = 5.43; 
    
    // Initialize Cartesian coordinates
    for(int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = planets[i].distance * AU_TO_KM;
        planets[i].y = 0; // For simplicity, we'll keep them in a 2D plane
    }
}

void updatePosition(Planet *planet, double timeStep) {
    // Calculate new position based on velocity
    double distanceCovered = planet->velocity * timeStep;
    planet->x += distanceCovered; // Simplified circular orbit - for real physics we'd need angles
    planet->y = sqrt(pow(AU_TO_KM * planet->distance, 2) - pow(planet->x, 2)); // y based on circle equation
}

void printPositions(Planet planets[], int size) {
    printf("\nCurrent Positions of the Solar System Planets:\n");
    for(int i = 0; i < size; i++) {
        printf("%s -> Position: (x: %.2f km, y: %.2f km)\n", planets[i].name, planets[i].x, planets[i].y);
    }
}