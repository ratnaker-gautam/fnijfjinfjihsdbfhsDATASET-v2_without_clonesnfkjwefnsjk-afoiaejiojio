//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: funny
// "Gravity Falls: The Solar Sys-tem Simulacrum"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Celestial bodies: what a star-studded cast!
typedef struct {
    double mass;             // Measured in "oomphs"
    double x, y;             // Positions in the celestial circus (AU)
    double vx, vy;           // Velocities (AU/yr)
    char *name;             // A celestial rock star's gotta have a name, right?
} celestial_body;

// Our solar system's A-list
celestial_body sun = {
    .mass = 1e30,       // It's a big ball of hot gas, after all
    .name = "Sol-ar Plexus"
};
celestial_body planets[] = {
    {
        .mass = 5e24,     // A hefty rock
        .name = "Merc-urial Madness"
    },
    {
        .mass = 1e25,     // A bit bigger, but still a pebble compared to Sol
        .name = "Venusian Volcano"
    },
    {
        .mass = 6e24,     // It's got a nice ring to it
        .name = "Terra Firma"
    },
    {
        .mass = 4e24,     // The Red Planet, but don't expect any little green men
        .name = "Mars Attacks!"
    },
    {
        .mass = 1.9e27,   // The gas giant, a true heavyweight
        .name = "Jupiter Ascending"
    },
    {
        .mass = 5.6e26,   // Another gas giant, but with those lovely rings
        .name = "Saturn-alia"
    },
    {
        .mass = 8.6e25,   // The ice giant, a bit of a loner
        .name = "Uranian Rhapsody"
    },
    {
        .mass = 1e26,     // The other ice giant, a bit of an oddball
        .name = "Neptunian Nonsense"
    },
};

// The grand cosmic stage
#define N_BODIES (sizeof(planets) / sizeof(celestial_body) + 1)

// Physical constants: the universe's secret recipe
#define G 6.674e-11  // Gravitational constant (AU^3/(yr^2 oomph))
#define DT 0.01     // Time step (yr)

// Main Event: Let the celestial dance commence!
int main() {
    // Initialize positions and velocities
    for (int i = 0; i < N_BODIES; i++) {
        // Random starting positions, within 1 AU
        planets[i].x = (rand() / (double)RAND_MAX - 0.5) * 1.0;
        planets[i].y = (rand() / (double)RAND_MAX - 0.5) * 1.0;

        // Random starting velocities, within 1 AU/yr
        planets[i].vx = (rand() / (double)RAND_MAX - 0.5) * 1.0;
        planets[i].vy = (rand() / (double)RAND_MAX - 0.5) * 1.0;
    }

    // Cue the celestial music, let the simulation begin!
    printf("Behold, the Solar System Symphony!\n\n");
    int t = 0;  // Cosmic timekeeper
    while (t < 1000) { // Let's not overdo it, shall we?
        // Calculate the forces on each celestial body
        for (int i = 0; i < N_BODIES; i++) {
            celestial_body *b1 = &planets[i];
            b1->vx = 0;  // Zero out the velocities
            b1->vy = 0;

            // Calculate the force from the Sun
            double dx = b1->x - sun.x;
            double dy = b1->y - sun.y;
            double r2 = dx * dx + dy * dy;
            double force = G * sun.mass * b1->mass / r2;

            // Calculate the unit vector in the direction of the force
            double ux = dx / sqrt(r2);
            double uy = dy / sqrt(r2);

            // Apply the force
            b1->vx += force * ux * DT;
            b1->vy += force * uy * DT;

            // Calculate the forces from the other planets
            for (int j = 0; j < N_BODIES; j++) {
                // Avoid self-interactions
                if (i == j) {
                    continue;
                }
                celestial_body *b2 = &planets[j];

                dx = b1->x - b2->x;
                dy = b1->y - b2->y;
                r2 = dx * dx + dy * dy;
                force = G * b1->mass * b2->mass / r2;

                ux = dx / sqrt(r2);
                uy = dy / sqrt(r2);

                b1->vx += force * ux * DT;
                b1->vy += force * uy * DT;
            }
        }

        // Update the positions and velocities of the celestial bodies
        for (int i = 0; i < N_BODIES; i++) {
            celestial_body *b = &planets[i];
            b->x += b->vx * DT;
            b->y += b->vy * DT;
        }
        t++;
    }

    // Encore! Display the final positions of the celestial bodies
    printf("\nThe Solar System's Curtain Call:\n");
    for (int i = 0; i < N_BODIES; i++) {
        celestial_body *b = &planets[i];
        printf("  %s: (%.2f, %.2f) AU\n", b->name, b->x, b->y);
    }

    // Curtains close!
    printf("\nThe Solar System's symphony comes to an end. Bravo!\n");
    return 0;
}