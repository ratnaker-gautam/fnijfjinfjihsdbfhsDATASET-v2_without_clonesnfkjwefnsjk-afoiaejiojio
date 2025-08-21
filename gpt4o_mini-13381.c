//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define NUM_PLANETS 8
#define PI 3.14159265358979323846

typedef struct {
    char name[20];
    float radius;     // Orbit radius
    float speed;      // Orbital speed
    float angle;      // Current angle in orbit
} Planet;

// Function declarations
void initializePlanets(Planet planets[]);
void updatePlanets(Planet planets[]);
void displaySolarSystem(const Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];

    initializePlanets(planets);
    
    while (1) {
        displaySolarSystem(planets);
        updatePlanets(planets);
        usleep(500000); // Sleep for half a second for smooth animation
    }

    return 0;
}

void initializePlanets(Planet planets[]) {
    // Initialize planets with name, radius, speed
    strcpy(planets[0].name, "Mercury"); planets[0].radius = 1;   planets[0].speed = 4.74;
    strcpy(planets[1].name, "Venus");   planets[1].radius = 1.5; planets[1].speed = 3.50;
    strcpy(planets[2].name, "Earth");   planets[2].radius = 2;   planets[2].speed = 2.98;
    strcpy(planets[3].name, "Mars");    planets[3].radius = 3;   planets[3].speed = 2.41;
    strcpy(planets[4].name, "Jupiter"); planets[4].radius = 5;   planets[4].speed = 1.31;
    strcpy(planets[5].name, "Saturn");  planets[5].radius = 7;   planets[5].speed = 0.97;
    strcpy(planets[6].name, "Uranus");  planets[6].radius = 9;   planets[6].speed = 0.68;
    strcpy(planets[7].name, "Neptune"); planets[7].radius = 11;  planets[7].speed = 0.54;

    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle = 0; // Start at an angle of 0 radians
    }
}

void updatePlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].speed * PI / 180); // Update angle based on speed
        if (planets[i].angle >= 2 * PI) {
            planets[i].angle -= 2 * PI; // Keep angle within 0 to 2*PI
        }
    }
}

void displaySolarSystem(const Planet planets[]) {
    system("clear"); // Clear the console for a new frame
    
    // Calculate positions in orbit
    for (int i = 0; i < NUM_PLANETS; i++) {
        int x = (int)(planets[i].radius * cos(planets[i].angle) * 10); // Scale for display
        int y = (int)(planets[i].radius * sin(planets[i].angle) * 10);

        // Print the planet in its position
        printf("%s is at position (%d, %d)\n", planets[i].name, x, y);
    }
}