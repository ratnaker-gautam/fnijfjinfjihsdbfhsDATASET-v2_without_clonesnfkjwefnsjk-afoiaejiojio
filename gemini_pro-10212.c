//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: funny
#include <ctype.h>
#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67408e-11 // Gravitational constant (N m^2 kg^-2)
#define PI 3.14159265358979323846

typedef struct {
    double mass; // Mass (kg)
    double radius; // Radius (m)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
} planet;

void update_velocity(planet *p, planet *other, double dt) {
    double dx = other->x - p->x;
    double dy = other->y - p->y;
    double r = sqrt(dx * dx + dy * dy);
    double force = G * p->mass * other->mass / (r * r);
    double ax = force * dx / r;
    double ay = force * dy / r;
    p->vx += ax * dt;
    p->vy += ay * dt;
}

void update_position(planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

void draw_planet(planet *p) {
    int x = (int)round(p->x);
    int y = (int)round(p->y);
    printf("\033[%d;%dH%c", y + 1, x + 1, p->mass > 1e24 ? 'O' : (p->mass > 1e21 ? 'o' : '.'));
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Set the locale to use the UTF-8 character set
    setlocale(LC_ALL, "");

    // Create the planets
    planet planets[] = {
        {1e24, 6.371e6, 0, 0, 0, 0}, // Earth
        {3e23, 6.052e6, 1.5e8, 0, 0, 15e3}, // Venus
        {4e23, 6.378e6, -1.5e8, 0, 0, -15e3}, // Mars
        {2e30, 6.991e8, 0, -1.5e11, 0, 30e3}, // Sun
    };

    // Set the initial time
    double t = 0;

    // The main simulation loop
    while (1) {
        // Clear the screen
        printf("\033[2J");

        // Update the velocities of the planets
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (i != j) {
                    update_velocity(&planets[i], &planets[j], 1e3);
                }
            }
        }

        // Update the positions of the planets
        for (int i = 0; i < 4; i++) {
            update_position(&planets[i], 1e3);
        }

        // Draw the planets
        for (int i = 0; i < 4; i++) {
            draw_planet(&planets[i]);
        }

        // Sleep for 10 milliseconds
        usleep(10000);

        // Update the time
        t += 1e3;
    }

    return 0;
}