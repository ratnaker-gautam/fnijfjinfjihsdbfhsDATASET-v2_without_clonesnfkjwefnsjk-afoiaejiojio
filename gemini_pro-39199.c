//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    double distance;
    double speed;
    double acceleration;
} Spacecraft;

typedef struct {
    double x;
    double y;
    double z;
} Vector;

double distance(Vector a, Vector b) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    double dz = b.z - a.z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

double time_to_travel(Spacecraft s, double distance) {
    double t = distance / s.speed;
    t += 0.5 * s.acceleration * t * t;
    return t;
}

double probability_of_invasion(Spacecraft s, double distance) {
    double p = 1.0;
    double t = time_to_travel(s, distance);
    p *= exp(-t / 1000.0); // Time decay factor
    p *= 1.0 / (4.0 * M_PI * distance * distance); // Distance decay factor
    p *= 0.01; // Base probability of invasion
    return p;
}

int main() {
    srand(time(NULL));

    // Initialize spacecraft parameters
    Spacecraft s;
    s.distance = 100.0; // Light years
    s.speed = 0.1; // Light years per year
    s.acceleration = 0.001; // Light years per year^2

    // Initialize Earth's position
    Vector earth;
    earth.x = 0.0;
    earth.y = 0.0;
    earth.z = 0.0;

    // Initialize alien spacecraft's position
    Vector alien;
    alien.x = 100.0;
    alien.y = 0.0;
    alien.z = 0.0;

    // Calculate the probability of invasion
    double p = probability_of_invasion(s, distance(earth, alien));

    // Print the result
    printf("Probability of alien invasion: %f\n", p);

    return 0;
}