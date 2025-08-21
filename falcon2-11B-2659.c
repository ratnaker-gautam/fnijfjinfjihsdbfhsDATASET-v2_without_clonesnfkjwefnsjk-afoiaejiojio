//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: light-weight
#include <stdio.h>
#include <math.h>

#define M_PI 3.14159265358979323846

struct Planet {
    double mass;
    double x;
    double y;
    double z;
};

double calculate_gravity(double mass1, double mass2, double distance) {
    return (mass1 * mass2) / pow(distance, 2);
}

void simulate_planet_gravity() {
    struct Planet earth, mars, mercury;

    earth.mass = 5.972e24;
    earth.x = 0.0;
    earth.y = 0.0;
    earth.z = 0.0;

    mars.mass = 6.39e23;
    mars.x = 1.524e11;
    mars.y = 2.626e11;
    mars.z = 3.379e11;

    mercury.mass = 3.302e23;
    mercury.x = 0.307e11;
    mercury.y = 0.461e11;
    mercury.z = 0.185e11;

    double earth_mars_distance = sqrt(pow(mars.x - earth.x, 2) + pow(mars.y - earth.y, 2) + pow(mars.z - earth.z, 2));
    double earth_mercury_distance = sqrt(pow(mercury.x - earth.x, 2) + pow(mercury.y - earth.y, 2) + pow(mercury.z - earth.z, 2));

    printf("Earth-Mars distance: %f km\n", earth_mars_distance);
    printf("Earth-Mercury distance: %f km\n\n", earth_mercury_distance);

    double earth_mars_gravity = calculate_gravity(earth.mass, mars.mass, earth_mars_distance);
    double earth_mercury_gravity = calculate_gravity(earth.mass, mercury.mass, earth_mercury_distance);

    printf("Gravity between Earth and Mars: %f m/s^2\n", earth_mars_gravity);
    printf("Gravity between Earth and Mercury: %f m/s^2\n\n", earth_mercury_gravity);
}

int main() {
    simulate_planet_gravity();
    return 0;
}