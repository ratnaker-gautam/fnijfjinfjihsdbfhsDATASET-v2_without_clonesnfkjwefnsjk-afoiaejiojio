//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: curious
#include <stdio.h>
#include <math.h>

// Gravitational constant
#define G 6.674e-11

// Masses of celestial bodies
#define M_SUN 1.989e30
#define M_EARTH 5.972e24
#define M_MOON 7.348e22
#define M_MARS 6.417e23

// Time step
#define DT 86400

// Number of bodies
#define N 4

// Velocity threshold for dormant bodies
#define V_DORMANT 1e-3

// Data structure for a celestial body
typedef struct {
    double m;       // Mass
    double x;       // X-coordinate
    double y;       // Y-coordinate
    double vx;      // X-velocity
    double vy;      // Y-velocity
    int dormant;   // Dormant flag
} Body;

// Array of celestial bodies
Body bodies[N] = {
    {M_SUN,  0,  0,  0,  0,  0},
    {M_EARTH,  1e11,  0,  0,  2e4,  0},
    {M_MOON,  1e11,  1e7,  0,  0,    -2e3},
    {M_MARS,  2e11,  0,  0,  1e4,  0}
};

// Update the velocities and positions of the bodies
void update_bodies() {
    for (int i = 0; i < N; i++) {
        // Calculate the acceleration on body i due to all other bodies
        double ax = 0, ay = 0;
        for (int j = 0; j < N; j++) {
            if (i == j) continue;
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double r = sqrt(dx*dx + dy*dy);
            double a = G * bodies[j].m / (r*r);
            ax += a * dx / r;
            ay += a * dy / r;
        }

        // Update the velocity of body i
        bodies[i].vx += ax * DT;
        bodies[i].vy += ay * DT;

        // Update the position of body i
        bodies[i].x += bodies[i].vx * DT;
        bodies[i].y += bodies[i].vy * DT;
    }
}

// Check if a body is dormant
int is_dormant(Body body) {
    return (fabs(body.vx) < V_DORMANT) && (fabs(body.vy) < V_DORMANT);
}

// Main function
int main() {
    // Time
    double t = 0;

    // Main loop
    while (t < 1e9) {
        // Update the velocities and positions of the bodies
        update_bodies();

        // Check if any bodies are dormant
        int dormant_count = 0;
        for (int i = 0; i < N; i++) {
            if (is_dormant(bodies[i])) {
                bodies[i].dormant = 1;
                dormant_count++;
            }
        }

        // Print the positions of the bodies
        printf("t = %.2f\n", t);
        for (int i = 0; i < N; i++) {
            printf("Body %d: (%.2e, %.2e)\n", i, bodies[i].x, bodies[i].y);
        }

        // If all bodies are dormant, exit the loop
        if (dormant_count == N) break;

        // Increment time
        t += DT;
    }

    return 0;
}