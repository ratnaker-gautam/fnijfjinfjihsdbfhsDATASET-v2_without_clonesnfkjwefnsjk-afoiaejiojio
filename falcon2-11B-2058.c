//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

struct planet {
    char name[50];
    double mass;
    double radius;
    double distance_from_sun;
};

struct planet earth;
struct planet mercury;
struct planet venus;
struct planet mars;
struct planet jupiter;
struct planet saturn;
struct planet uranus;
struct planet neptune;

int main() {
    // Initialize planet data
    strcpy(earth.name, "Earth");
    earth.mass = 5.972e24;
    earth.radius = 6371;
    earth.distance_from_sun = 1;

    strcpy(mercury.name, "Mercury");
    mercury.mass = 3.302e23;
    mercury.radius = 2439;
    mercury.distance_from_sun = 0.387;

    strcpy(venus.name, "Venus");
    venus.mass = 4.867e24;
    venus.radius = 6052;
    venus.distance_from_sun = 0.723;

    strcpy(mars.name, "Mars");
    mars.mass = 6.39e23;
    mars.radius = 3390;
    mars.distance_from_sun = 1.524;

    strcpy(jupiter.name, "Jupiter");
    jupiter.mass = 1.898e27;
    jupiter.radius = 69911;
    jupiter.distance_from_sun = 5.2;

    strcpy(saturn.name, "Saturn");
    saturn.mass = 5.685e26;
    saturn.radius = 58232;
    saturn.distance_from_sun = 9.58;

    strcpy(uranus.name, "Uranus");
    uranus.mass = 8.681e25;
    uranus.radius = 25362;
    uranus.distance_from_sun = 19.18;

    strcpy(neptune.name, "Neptune");
    neptune.mass = 1.024e26;
    neptune.radius = 24622;
    neptune.distance_from_sun = 30.07;

    // Calculate distances between planets
    double distance_mercury_earth = sqrt(pow(mercury.distance_from_sun, 2) + pow(earth.distance_from_sun, 2));
    printf("Distance between Mercury and Earth: %f\n", distance_mercury_earth);

    double distance_venus_earth = sqrt(pow(venus.distance_from_sun, 2) + pow(earth.distance_from_sun, 2));
    printf("Distance between Venus and Earth: %f\n", distance_venus_earth);

    // Print planet data
    printf("Planet\tName\tMass\tRadius\tDistance from Sun\n");
    printf("Earth\t%s\t%f\t%f\t%f\n", earth.name, earth.mass, earth.radius, earth.distance_from_sun);
    printf("Mercury\t%s\t%f\t%f\t%f\n", mercury.name, mercury.mass, mercury.radius, mercury.distance_from_sun);
    printf("Venus\t%s\t%f\t%f\t%f\n", venus.name, venus.mass, venus.radius, venus.distance_from_sun);
    printf("Mars\t%s\t%f\t%f\t%f\n", mars.name, mars.mass, mars.radius, mars.distance_from_sun);
    printf("Jupiter\t%s\t%f\t%f\t%f\n", jupiter.name, jupiter.mass, jupiter.radius, jupiter.distance_from_sun);
    printf("Saturn\t%s\t%f\t%f\t%f\n", saturn.name, saturn.mass, saturn.radius, saturn.distance_from_sun);
    printf("Uranus\t%s\t%f\t%f\t%f\n", uranus.name, uranus.mass, uranus.radius, uranus.distance_from_sun);
    printf("Neptune\t%s\t%f\t%f\t%f\n", neptune.name, neptune.mass, neptune.radius, neptune.distance_from_sun);

    return 0;
}