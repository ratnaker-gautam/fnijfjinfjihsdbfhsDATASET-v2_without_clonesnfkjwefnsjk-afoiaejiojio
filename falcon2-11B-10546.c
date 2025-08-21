//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: happy
#include <stdio.h>

// Define the structure for a planet
struct Planet {
    char name[20];
    int mass;
    double radius;
    double distanceFromSun;
};

// Define the structure for a solar system
struct SolarSystem {
    struct Planet earth;
    struct Planet moon;
    struct Planet sun;
};

int main() {
    // Create a new solar system
    struct SolarSystem system = {
        { "Earth", 5, 6371, 0 },
        { "Moon", 1, 1738, 60 },
        { "Sun", 100000, 695500, 0 }
    };
    
    // Print out information about the solar system
    printf("Solar System Info:\n");
    printf("Name: %s\n", system.sun.name);
    printf("Mass: %d\n", system.sun.mass);
    printf("Radius: %f\n", system.sun.radius);
    printf("Distance from Sun: %f\n", system.earth.distanceFromSun);
    printf("Name: %s\n", system.earth.name);
    printf("Mass: %d\n", system.earth.mass);
    printf("Radius: %f\n", system.earth.radius);
    printf("Distance from Sun: %f\n", system.moon.distanceFromSun);
    printf("Name: %s\n", system.moon.name);
    printf("Mass: %d\n", system.moon.mass);
    printf("Radius: %f\n", system.moon.radius);
    printf("\n");
    
    // Calculate the time it takes for one revolution around the sun
    double revolutionTime = (system.sun.distanceFromSun / system.earth.distanceFromSun);
    printf("Time for one revolution around the sun: %f seconds\n", revolutionTime);
    
    // Calculate the orbital period of the moon around the earth
    double orbitalPeriod = (system.earth.distanceFromSun / system.moon.distanceFromSun);
    printf("Orbital period of the moon around the earth: %f hours\n", orbitalPeriod);
    
    return 0;
}