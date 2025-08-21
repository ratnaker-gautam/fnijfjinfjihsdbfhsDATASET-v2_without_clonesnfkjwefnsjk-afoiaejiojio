//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: systematic
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (N m^2 kg^-2)
#define DT 1.0 // Time step (s)


typedef struct {
    double mass; // Mass (kg)
    double x; // Position (m)
    double y; // Position (m)
    double vx; // Velocity (m/s)
    double vy; // Velocity (m/s)
} Planet;

void update_forces(Planet *planets, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r = sqrt(dx * dx + dy * dy);
            double force = G * planets[i].mass * planets[j].mass / (r * r);
            double theta = atan2(dy, dx);
            planets[i].vx -= force * cos(theta) / planets[i].mass * DT;
            planets[i].vy -= force * sin(theta) / planets[i].mass * DT;
            planets[j].vx += force * cos(theta) / planets[j].mass * DT;
            planets[j].vy += force * sin(theta) / planets[j].mass * DT;
        }
    }
}

void update_positions(Planet *planets, int n) {
    for (int i = 0; i < n; i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
    }
}

int main() {
    int n = 3; // Number of planets
    Planet planets[] = {
        {1e24, 0.0, 0.0, 0.0, 0.0}, // Sun
        {5.97e24, 1e11, 0.0, 0.0, 30000.0}, // Earth
        {1.899e27, 1.5e11, 0.0, 0.0, 20000.0}, // Jupiter
    };
    
    for (int i = 0; i < 10000; i++) {
        update_forces(planets, n);
        update_positions(planets, n);
    }
    
    for (int i = 0; i < n; i++) {
        printf("Planet %d: (%.2lf, %.2lf)\n", i, planets[i].x, planets[i].y);
    }
    
    return 0;
}