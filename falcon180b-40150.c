//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.67430e-11 // Gravitational constant

// Define the planets
struct planet {
    char name[20];
    double mass;
    double radius;
    double distance;
    double velocity;
    double acceleration;
};

int main() {
    int num_planets;
    printf("Enter the number of planets: ");
    scanf("%d", &num_planets);

    struct planet planets[num_planets];

    // Initialize the planets
    for (int i = 0; i < num_planets; i++) {
        printf("Enter the name of planet %d: ", i + 1);
        scanf("%s", planets[i].name);

        printf("Enter the mass of planet %s: ", planets[i].name);
        scanf("%lf", &planets[i].mass);

        printf("Enter the radius of planet %s: ", planets[i].name);
        scanf("%lf", &planets[i].radius);

        planets[i].distance = 0;
        planets[i].velocity = 0;
        planets[i].acceleration = 0;
    }

    // Simulate the solar system
    double dt = 0.1; // Time step
    srand(time(NULL));
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < num_planets - 1; j++) {
            // Calculate the gravitational force between planets
            double dx = planets[j+1].distance - planets[j].distance;
            double dy = planets[j+1].velocity - planets[j].velocity;
            double r = sqrt(dx*dx + dy*dy);
            double f = G * planets[j].mass * planets[j+1].mass / (r*r);

            // Update the acceleration of each planet
            planets[j].acceleration += f * dx / r;
            planets[j+1].acceleration -= f * dx / r;
        }

        // Update the velocity and distance of each planet
        for (int j = 0; j < num_planets; j++) {
            planets[j].velocity += planets[j].acceleration * dt;
            planets[j].distance += planets[j].velocity * dt;
        }
    }

    // Print the final positions of the planets
    printf("\nFinal positions:\n");
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %s: Distance %.2lf, Velocity %.2lf\n", planets[i].name, planets[i].distance, planets[i].velocity);
    }

    return 0;
}