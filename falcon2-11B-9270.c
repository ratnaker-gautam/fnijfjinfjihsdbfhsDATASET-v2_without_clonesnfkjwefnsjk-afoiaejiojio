//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
    double z;
    double mass;
    char name[50];
} planet;

planet earth, mars, jupiter, saturn, uranus, neptune;

double distance(planet p1, planet p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    double dz = p1.z - p2.z;
    return sqrt(dx*dx + dy*dy + dz*dz);
}

void print_planets() {
    printf("--------------------------------\n");
    printf("Earth: x=%f, y=%f, z=%f, mass=%f, name=%s\n", earth.x, earth.y, earth.z, earth.mass, earth.name);
    printf("Mars: x=%f, y=%f, z=%f, mass=%f, name=%s\n", mars.x, mars.y, mars.z, mars.mass, mars.name);
    printf("Jupiter: x=%f, y=%f, z=%f, mass=%f, name=%s\n", jupiter.x, jupiter.y, jupiter.z, jupiter.mass, jupiter.name);
    printf("Saturn: x=%f, y=%f, z=%f, mass=%f, name=%s\n", saturn.x, saturn.y, saturn.z, saturn.mass, saturn.name);
    printf("Uranus: x=%f, y=%f, z=%f, mass=%f, name=%s\n", uranus.x, uranus.y, uranus.z, uranus.mass, uranus.name);
    printf("Neptune: x=%f, y=%f, z=%f, mass=%f, name=%s\n", neptune.x, neptune.y, neptune.z, neptune.mass, neptune.name);
    printf("--------------------------------\n");
}

int main() {
    earth.x = 0;
    earth.y = 0;
    earth.z = 0;
    earth.mass = 1;
    strcpy(earth.name, "Earth");

    mars.x = 5;
    mars.y = 0;
    mars.z = 0;
    mars.mass = 0.1;
    strcpy(mars.name, "Mars");

    jupiter.x = -5;
    jupiter.y = 0;
    jupiter.z = 0;
    jupiter.mass = 10;
    strcpy(jupiter.name, "Jupiter");

    saturn.x = -10;
    saturn.y = 0;
    saturn.z = 0;
    saturn.mass = 1;
    strcpy(saturn.name, "Saturn");

    uranus.x = -15;
    uranus.y = 0;
    uranus.z = 0;
    uranus.mass = 0.5;
    strcpy(uranus.name, "Uranus");

    neptune.x = -20;
    neptune.y = 0;
    neptune.z = 0;
    neptune.mass = 0.1;
    strcpy(neptune.name, "Neptune");

    print_planets();

    printf("Distance from Earth to Mars: %f\n", distance(earth, mars));
    printf("Distance from Earth to Jupiter: %f\n", distance(earth, jupiter));
    printf("Distance from Earth to Saturn: %f\n", distance(earth, saturn));
    printf("Distance from Earth to Uranus: %f\n", distance(earth, uranus));
    printf("Distance from Earth to Neptune: %f\n", distance(earth, neptune));

    return 0;
}