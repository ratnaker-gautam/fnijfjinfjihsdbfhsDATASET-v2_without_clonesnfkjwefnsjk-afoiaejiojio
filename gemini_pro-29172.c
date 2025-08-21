//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: enthusiastic
#include <stdio.h>
#include <math.h>

// Astronomical constants
#define AU 1.496e11 // 1 astronomical unit in meters
#define EARTH_MASS 5.972e24 // Earth's mass in kilograms
#define SUN_MASS 1.989e30 // Sun's mass in kilograms
#define G 6.674e-11 // Gravitational constant in N*(m^2)/(kg^2)

// Planet properties
typedef struct {
    double mass; // Mass in kilograms
    double radius; // Radius in meters
    double distance; // Distance from the Sun in AU
    double orbital_period; // Orbital period in Earth years
} Planet;

// Initialize the planets
Planet planets[] = {
    {EARTH_MASS, 6.371e6, 1.0, 1.0},
    {0.330e24, 2.44e6, 0.39, 0.24},
    {48.685e24, 6.052e6, 1.52, 1.0},
    {86.832e24, 6.378e6, 5.2, 2.41},
    {102.43e24, 6.027e6, 9.54, 4.6},
    {568.46e24, 2.576e6, 19.22, 11.86},
    {86.054e24, 2.477e6, 30.11, 29.5},
    {102.43e24, 2.865e6, 39.54, 84.01},
    {13.03e24, 2.326e6, 77.25, 164.8}
};

// Compute the gravitational force between two planets
double gravity(Planet p1, Planet p2) {
    double dx = p1.distance - p2.distance;
    double dy = 0.0;
    double dz = 0.0;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    return G * p1.mass * p2.mass / (r*r);
}

// Update the planets' positions and velocities
void update(double dt) {
    for (int i = 0; i < 9; i++) {
        Planet p1 = planets[i];
        for (int j = 0; j < 9; j++) {
            if (i != j) {
                Planet p2 = planets[j];
                double f = gravity(p1, p2);
                double a_x = f / p1.mass;
                double a_y = 0.0;
                double a_z = 0.0;
                p1.distance += a_x * dt;
            }
        }
    }
}

// Main function
int main() {
    // Time step in Earth years
    double dt = 0.001;
    
    // Simulation time in Earth years
    double t = 0.0;
    
    printf("Time = %lf\n", t);
    for (int i = 0; i < 9; i++) {
        printf("Planet %d: distance = %lf AU\n", i, planets[i].distance);
    }
    
    while (1) {
        t += dt;
        update(dt);
        
        if (t >= 10.0) {
            break;
        }
        
        printf("Time = %lf\n", t);
        for (int i = 0; i < 9; i++) {
            printf("Planet %d: distance = %lf AU\n", i, planets[i].distance);
        }
    }
    
    return 0;
}