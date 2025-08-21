//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CELESTIAL_BODIES 10

typedef struct {
    char name[30];
    char type[20]; // e.g., planet, moon, asteroid
    float distance_from_sun; // in million km
    float radius; // in km
} CelestialBody;

void displayBodyInfo(CelestialBody body) {
    printf("Name: %s\n", body.name);
    printf("Type: %s\n", body.type);
    printf("Distance from the Sun: %.2f million km\n", body.distance_from_sun);
    printf("Radius: %.2f km\n", body.radius);
    printf("______________________________\n");
}

void initializeSolarSystem(CelestialBody solarSystem[]) {
    // Adding planets
    strcpy(solarSystem[0].name, "Mercury");
    strcpy(solarSystem[0].type, "Planet");
    solarSystem[0].distance_from_sun = 57.91; // million km
    solarSystem[0].radius = 2439.7; // km

    strcpy(solarSystem[1].name, "Venus");
    strcpy(solarSystem[1].type, "Planet");
    solarSystem[1].distance_from_sun = 108.2; // million km
    solarSystem[1].radius = 6051.8; // km

    strcpy(solarSystem[2].name, "Earth");
    strcpy(solarSystem[2].type, "Planet");
    solarSystem[2].distance_from_sun = 149.6; // million km
    solarSystem[2].radius = 6371.0; // km

    strcpy(solarSystem[3].name, "Mars");
    strcpy(solarSystem[3].type, "Planet");
    solarSystem[3].distance_from_sun = 227.9; // million km
    solarSystem[3].radius = 3389.5; // km

    strcpy(solarSystem[4].name, "Jupiter");
    strcpy(solarSystem[4].type, "Planet");
    solarSystem[4].distance_from_sun = 778.6; // million km
    solarSystem[4].radius = 69911; // km

    strcpy(solarSystem[5].name, "Saturn");
    strcpy(solarSystem[5].type, "Planet");
    solarSystem[5].distance_from_sun = 1433.5; // million km
    solarSystem[5].radius = 58232; // km

    strcpy(solarSystem[6].name, "Uranus");
    strcpy(solarSystem[6].type, "Planet");
    solarSystem[6].distance_from_sun = 2872.5; // million km
    solarSystem[6].radius = 25362; // km

    strcpy(solarSystem[7].name, "Neptune");
    strcpy(solarSystem[7].type, "Planet");
    solarSystem[7].distance_from_sun = 4495.1; // million km
    solarSystem[7].radius = 24622; // km

    // Adding some moons
    strcpy(solarSystem[8].name, "Moon");
    strcpy(solarSystem[8].type, "Moon");
    solarSystem[8].distance_from_sun = 0.3844; // million km (average distance to Earth)
    solarSystem[8].radius = 1737.4; // km

    strcpy(solarSystem[9].name, "Europa");
    strcpy(solarSystem[9].type, "Moon");
    solarSystem[9].distance_from_sun = 628.3; // million km (average distance to Jupiter)
    solarSystem[9].radius = 1560.8; // km
}

int main() {
    CelestialBody solarSystem[MAX_CELESTIAL_BODIES];

    initializeSolarSystem(solarSystem);

    printf("Welcome to the Solar System Simulation!\n");
    printf("Here are the celestial bodies:\n");
    printf("______________________________\n");

    for (int i = 0; i < MAX_CELESTIAL_BODIES; i++) {
        displayBodyInfo(solarSystem[i]);
    }

    printf("End of simulation.\n");
    return 0;
}