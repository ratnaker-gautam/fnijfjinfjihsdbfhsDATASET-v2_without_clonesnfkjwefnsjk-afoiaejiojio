//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct planet {
    char name[50];
    double mass;
    double radius;
    double semi_major_axis;
    double eccentricity;
    double inclination;
    double period;
} planet;

typedef struct solar_system {
    planet earth;
    planet venus;
    planet mars;
    planet jupiter;
} solar_system;

int main() {
    solar_system solarSystem = {
           .earth = {
               .name = "Earth",
               .mass = 5.972e24,
               .radius = 6.371e6,
               .semi_major_axis = 1.00078e11,
               .eccentricity = 0.016700000000000002,
               .inclination = 0.0,
               .period = 365.25
            },
           .venus = {
               .name = "Venus",
               .mass = 4.867e24,
               .radius = 6.051e6,
               .semi_major_axis = 1.082e11,
               .eccentricity = 0.0071400000000000005,
               .inclination = 3.394,
               .period = 224.700
            },
           .mars = {
               .name = "Mars",
               .mass = 6.418e23,
               .radius = 3.397e6,
               .semi_major_axis = 2.275e11,
               .eccentricity = 0.093400000000000003,
               .inclination = 1.849,
               .period = 686.98
            },
           .jupiter = {
               .name = "Jupiter",
               .mass = 1.898e27,
               .radius = 6.991e7,
               .semi_major_axis = 5.203e11,
               .eccentricity = 0.048500000000000003,
               .inclination = 1.304,
               .period = 4332.8
            }
    };

    printf("The Earth is %s with a mass of %lf kg, a radius of %lf km, a semi-major axis of %lf km, an eccentricity of %lf, an inclination of %lf degrees, and a period of %lf days.\n", solarSystem.earth.name, solarSystem.earth.mass, solarSystem.earth.radius, solarSystem.earth.semi_major_axis, solarSystem.earth.eccentricity, solarSystem.earth.inclination, solarSystem.earth.period);

    printf("The Venus is %s with a mass of %lf kg, a radius of %lf km, a semi-major axis of %lf km, an eccentricity of %lf, an inclination of %lf degrees, and a period of %lf days.\n", solarSystem.venus.name, solarSystem.venus.mass, solarSystem.venus.radius, solarSystem.venus.semi_major_axis, solarSystem.venus.eccentricity, solarSystem.venus.inclination, solarSystem.venus.period);

    printf("The Mars is %s with a mass of %lf kg, a radius of %lf km, a semi-major axis of %lf km, an eccentricity of %lf, an inclination of %lf degrees, and a period of %lf days.\n", solarSystem.mars.name, solarSystem.mars.mass, solarSystem.mars.radius, solarSystem.mars.semi_major_axis, solarSystem.mars.eccentricity, solarSystem.mars.inclination, solarSystem.mars.period);

    printf("The Jupiter is %s with a mass of %lf kg, a radius of %lf km, a semi-major axis of %lf km, an eccentricity of %lf, an inclination of %lf degrees, and a period of %lf days.\n", solarSystem.jupiter.name, solarSystem.jupiter.mass, solarSystem.jupiter.radius, solarSystem.jupiter.semi_major_axis, solarSystem.jupiter.eccentricity, solarSystem.jupiter.inclination, solarSystem.jupiter.period);

    return 0;
}