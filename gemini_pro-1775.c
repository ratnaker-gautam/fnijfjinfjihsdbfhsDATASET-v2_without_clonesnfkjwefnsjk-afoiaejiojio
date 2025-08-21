//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Body;

#define G 6.674e-11
#define DT 1e6
#define STEPS 1000

Body bodies[] = {
    {1.989e30, 0, 0, 0, 0}, // Sun
    {5.972e24, 5.79e10, 0, 0, 1222}, // Earth
    {7.348e22, 1.082e11, 0, 0, 969}, // Mars
    {1.899e27, 7.785e11, 0, 0, 474}, // Jupiter
    {5.685e26, 1.427e12, 0, 0, 360} // Saturn
};

int main() {
    // Calculate the force on each body
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double r = sqrt(dx * dx + dy * dy);
            double f = G * bodies[i].mass * bodies[j].mass / (r * r);
            double fx = f * dx / r;
            double fy = f * dy / r;
            bodies[i].vx += fx * DT / bodies[i].mass;
            bodies[i].vy += fy * DT / bodies[i].mass;
            bodies[j].vx -= fx * DT / bodies[j].mass;
            bodies[j].vy -= fy * DT / bodies[j].mass;
        }
    }

    // Update the positions of the bodies
    for (int i = 0; i < 5; i++) {
        bodies[i].x += bodies[i].vx * DT;
        bodies[i].y += bodies[i].vy * DT;
    }

    // Print the positions of the bodies
    for (int i = 0; i < 5; i++) {
        printf("%28.16f %28.16f\n", bodies[i].x, bodies[i].y);
    }

    return 0;
}