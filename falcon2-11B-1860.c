//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265

typedef struct {
    int planet_id;
    int num_moons;
    double mass;
    double radius;
    double rotation_period;
    double orbit_period;
    double eccentricity;
    double inclination;
    double longitude_of_ascending_node;
    double mean_anomaly;
    double argument_of_periapsis;
} Planet;

typedef struct {
    int planet_id;
    double x;
    double y;
    double z;
} Moon;

Planet planets[8] = {
    {1, 0, 1.989e30, 6.95e8, 7.292e-5, 1.079e11, 0.0167, 0.0, 0.0, 0.0, 0.0},
    {2, 0, 1.989e30, 6.95e8, 3.057e-5, 1.079e11, 0.0167, 0.0, 0.0, 0.0, 0.0},
    {3, 0, 1.989e30, 6.95e8, 3.044e-5, 1.079e11, 0.0167, 0.0, 0.0, 0.0, 0.0},
    {4, 0, 1.989e30, 6.95e8, 3.008e-5, 1.079e11, 0.0167, 0.0, 0.0, 0.0, 0.0},
    {5, 0, 1.989e30, 6.95e8, 2.986e-5, 1.079e11, 0.0167, 0.0, 0.0, 0.0, 0.0},
    {6, 0, 1.989e30, 6.95e8, 2.926e-5, 1.079e11, 0.0167, 0.0, 0.0, 0.0, 0.0},
    {7, 0, 1.989e30, 6.95e8, 2.897e-5, 1.079e11, 0.0167, 0.0, 0.0, 0.0, 0.0},
    {8, 0, 1.989e30, 6.95e8, 2.875e-5, 1.079e11, 0.0167, 0.0, 0.0, 0.0, 0.0},
};

Moon moons[8] = {
    {1, 0.0, 0.0, 0.0},
    {2, 0.0, 0.0, 0.0},
    {3, 0.0, 0.0, 0.0},
    {4, 0.0, 0.0, 0.0},
    {5, 0.0, 0.0, 0.0},
    {6, 0.0, 0.0, 0.0},
    {7, 0.0, 0.0, 0.0},
    {8, 0.0, 0.0, 0.0},
};

int main() {
    srand(time(0));

    for (int i = 0; i < 8; i++) {
        printf("Planet %d:\n", planets[i].planet_id);
        printf("  Mass: %.2f x 10^30 kg\n", planets[i].mass);
        printf("  Radius: %.2f x 10^8 m\n", planets[i].radius);
        printf("  Rotation period: %.2f s\n", planets[i].rotation_period);
        printf("  Orbit period: %.2f y\n", planets[i].orbit_period);
        printf("  Eccentricity: %.2f\n", planets[i].eccentricity);
        printf("  Inclination: %.2f degrees\n", planets[i].inclination);
        printf("  Longitude of ascending node: %.2f degrees\n", planets[i].longitude_of_ascending_node);
        printf("  Mean anomaly: %.2f degrees\n", planets[i].mean_anomaly);
        printf("  Argument of periapsis: %.2f degrees\n\n", planets[i].argument_of_periapsis);

        for (int j = 0; j < planets[i].num_moons; j++) {
            printf("  Moon %d:\n", moons[i].planet_id);
            printf("    Position: (%.2f, %.2f, %.2f)\n", moons[i].x, moons[i].y, moons[i].z);
        }
        printf("\n");
    }

    return 0;
}