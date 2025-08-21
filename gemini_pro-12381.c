//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11     // Gravitational constant
#define AU 1.496e11     // Astronomical unit (distance from Earth to the Sun)
#define MASS_SUN 1.989e30 // Mass of the Sun (kg)
#define MASS_EARTH 5.972e24 // Mass of the Earth (kg)
#define MASS_MOON 7.348e22  // Mass of the Moon (kg)

typedef struct {
    double x, y, z;     // Position (AU)
    double vx, vy, vz;  // Velocity (AU/day)
    double m;          // Mass (kg)
} Body;

Body bodies[] = {
    {0, 0, 0, 0, 0, 0, MASS_SUN},                 // Sun
    {1, 0, 0, 0, 2*M_PI, 0, MASS_EARTH},           // Earth
    {1.01, 0, 0, 0, -2*M_PI, 0, MASS_MOON},         // Moon
};

const int N_BODIES = sizeof(bodies) / sizeof(Body);

void update_forces(Body *bodies) {
    for (int i = 0; i < N_BODIES; i++) {
        for (int j = i+1; j < N_BODIES; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double dist_sq = dx*dx + dy*dy + dz*dz;
            double force = G * bodies[i].m * bodies[j].m / dist_sq;
            bodies[i].vx += force * dx / sqrt(dist_sq);
            bodies[i].vy += force * dy / sqrt(dist_sq);
            bodies[i].vz += force * dz / sqrt(dist_sq);
            bodies[j].vx -= force * dx / sqrt(dist_sq);
            bodies[j].vy -= force * dy / sqrt(dist_sq);
            bodies[j].vz -= force * dz / sqrt(dist_sq);
        }
    }
}

void update_positions(Body *bodies, double dt) {
    for (int i = 0; i < N_BODIES; i++) {
        bodies[i].x += dt * bodies[i].vx;
        bodies[i].y += dt * bodies[i].vy;
        bodies[i].z += dt * bodies[i].vz;
    }
}

void print_positions(Body *bodies) {
    for (int i = 0; i < N_BODIES; i++) {
        printf("(%f, %f, %f)", bodies[i].x, bodies[i].y, bodies[i].z);
        if (i < N_BODIES-1) printf(", ");
    }
    printf("\n");
}

int main() {
    double dt = 1;       // Time step (days)
    double t = 0;        // Time (days)
    int n_steps = 100;  // Number of time steps

    printf("Starry, starry night, paint your palette blue and grey\nLook out on a summer's day, with eyes that know the darkness in my soul\n");
    printf("Colors swirling in the sky, blending into one another, dancing in a cosmic waltzy rhythm\n");

    for (int i = 0; i < n_steps; i++) {
        update_forces(bodies);
        update_positions(bodies, dt);
        t += dt;
        print_positions(bodies);
    }

    printf("Let us go then, you and I, when the evening is spread out against the sky\nLike a patient etherized upon a table\n");
    printf("Let us go, through certain half-deserted streets, the muttering retreats\nOf restless nights in one-night cheap hotels\n");
    printf("And gasp and stumble after beds, and with no further complications spread your coat upon the floor\nJust you and I\n");
    return 0;
}