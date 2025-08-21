//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: romantic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define TIMESTEP 0.01
#define NUM_PLANETS 5

typedef struct {
    char name[30];
    double mass;    // Mass in kg
    double x;       // Position x in meters
    double y;       // Position y in meters
    double vx;      // Velocity x in m/s
    double vy;      // Velocity y in m/s
} Planet;

void initializePlanets(Planet planets[]) {
    // A captivating dance of planets with their charming attributes
    strcpy(planets[0].name, "Lover1");
    planets[0].mass = 5.972e24; // Earth's mass
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;

    strcpy(planets[1].name, "Lover2");
    planets[1].mass = 7.348e22; // Moon's mass
    planets[1].x = 384400000; // Distance from Earth to Moon
    planets[1].y = 0;
    planets[1].vx = 0;
    planets[1].vy = 1022; // Orbital speed of Moon

    strcpy(planets[2].name, "Lover3");
    planets[2].mass = 6.4171e23; // Mars' mass
    planets[2].x = 227943824000; // Distance from Sun to Mars
    planets[2].y = 0;
    planets[2].vx = 0;
    planets[2].vy = 24077; // Orbital speed of Mars

    strcpy(planets[3].name, "Lover4");
    planets[3].mass = 1.989e30; // Sun's mass
    planets[3].x = 0;
    planets[3].y = 0;
    planets[3].vx = 0;
    planets[3].vy = 0;

    strcpy(planets[4].name, "Lover5");
    planets[4].mass = 10.243e24; // Saturn's mass
    planets[4].x = 1433453700000; // Distance from Sun to Saturn
    planets[4].y = 0;
    planets[4].vx = 0;
    planets[4].vy = 9697; // Orbital speed of Saturn
}

void updatePositions(Planet planets[]) {
    double ax[NUM_PLANETS] = {0};
    double ay[NUM_PLANETS] = {0};

    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                ax[i] += force * dx / (planets[i].mass * distance);
                ay[i] += force * dy / (planets[i].mass * distance);
            }
        }
        // Update the planet's velocity with love
        planets[i].vx += ax[i] * TIMESTEP;
        planets[i].vy += ay[i] * TIMESTEP;
        // Update the planet's position - a fleeting moment in time
        planets[i].x += planets[i].vx * TIMESTEP;
        planets[i].y += planets[i].vy * TIMESTEP;
    }
}

void printPositions(Planet planets[]) {
    // In the starlit sky, we share our coordinates
    printf("Positions of the celestial lovers:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%.2e, %.2e) | Velocity: (%.2f, %.2f)\n",
               planets[i].name, planets[i].x, planets[i].y, 
               planets[i].vx, planets[i].vy);
    }
}

int main() {
    srand(time(NULL));
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    // The cosmic ballet unfolds over time
    for (int step = 0; step < 1000; step++) {
        updatePositions(planets);
        printPositions(planets);
        printf("\n");
        usleep(50000); // Sleep to create a sense of time passing
    }
    
    return 0;
}