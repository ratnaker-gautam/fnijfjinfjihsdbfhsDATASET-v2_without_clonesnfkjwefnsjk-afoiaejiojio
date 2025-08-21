//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

//Constants
#define G 6.674e-11 // Gravitational constant in N m^2 / kg^2
#define M_EARTH 5.97e24 // Mass of the earth in kg
#define R_EARTH 6.37e6 // Radius of the earth in m

//Structure to represent a planet
typedef struct {
    double mass; // Mass in kg
    double radius; // Radius in m
    double x; // X position in m
    double y; // Y position in m
    double vx; // X velocity in m/s
    double vy; // Y velocity in m/s
} Planet;

//Function to calculate the force between two planets
void calculateForce(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);
    double F = G * p1->mass * p2->mass / (r * r);
    double theta = atan2(dy, dx);
    p1->vx += F * cos(theta) / p1->mass;
    p1->vy += F * sin(theta) / p1->mass;
    p2->vx -= F * cos(theta) / p2->mass;
    p2->vy -= F * sin(theta) / p2->mass;
}

//Function to update the position and velocity of a planet
void updatePlanet(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->vx += G*M_EARTH/((p->x*p->x)+(p->y*p->y)) * dt;
    p->vy += G*M_EARTH/((p->x*p->x)+(p->y*p->y)) * dt;
}

int main() {
    //Initialize the planets
    Planet sun = {1.989e30, 6.96e8, 0, 0, 0, 0};
    Planet mercury = {0.330e24, 2.44e6, -2.4e10, 0, 0, 47400};
    Planet venus = {4.86e24, 6.05e6, -1.2e10, 0, 0, 35000};
    Planet earth = {5.97e24, 6.37e6, 0, 0, 0, 30000};
    Planet mars = {0.642e24, 3.39e6, 2.4e10, 0, 0, 24100};
    Planet jupiter = {1898e24, 7.14e7, -7.4e10, 0, 0, 13100};
    Planet saturn = {568e24, 6.03e7, -1.4e11, 0, 0, 9600};
    Planet uranus = {86e24, 2.56e7, -2.8e11, 0, 0, 6800};
    Planet neptune = {102e24, 2.48e7, -4.5e11, 0, 0, 5400};

    //Planet array
    Planet planets[] = {sun, mercury, venus, earth, mars, jupiter, saturn, uranus, neptune};

    //Time step
    double dt = 1000; // Seconds

    //Simulation time
    double t = 0; // Seconds

    //Run the simulation
    while (t < 1e8) {//100 years
        //Calculate the forces between all pairs of planets
        for (int i = 0; i < 9; i++) {
            for (int j = i + 1; j < 9; j++) {
                calculateForce(&planets[i], &planets[j]);
            }
        }

        //Update the position and velocity of all planets
        for (int i = 0; i < 9; i++) {
            updatePlanet(&planets[i], dt);
        }
        
        //Print the positions of the planets
        printf("Time: %.2f years\n", t / 3.156e7);
        for (int i = 0; i < 9; i++) {
            printf("Planet %d: (%.2f, %.2f) m\n", i + 1, planets[i].x, planets[i].y);
        }
        printf("\n");

        //Increment the time
        t += dt;
    }

    return 0;
}