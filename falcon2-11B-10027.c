//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: brave
#include <stdio.h>
#include <math.h>

typedef struct {
    double mass;
    double x;
    double y;
    double z;
} planet;

planet earth = {1.0, 0.0, 0.0, 0.0};
planet mars = {0.1, 0.5, 0.0, 0.0};
planet venus = {0.82, -0.72, 0.0, 0.0};
planet jupiter = {1.898e-6, 0.5, 0.0, 0.0};
planet saturn = {5.68e-6, -0.5, 0.0, 0.0};
planet uranus = {2.88e-6, -0.42, 0.0, 0.0};
planet neptune = {1.02e-6, -0.33, 0.0, 0.0};

double distance(planet p1, planet p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    double dz = p1.z - p2.z;
    return sqrt(dx*dx + dy*dy + dz*dz);
}

int main() {
    printf("Simulation of the Solar System\n");
    printf("---------------------------------\n");
    printf("Earth: %lf\n", earth.mass);
    printf("Mars: %lf\n", mars.mass);
    printf("Venus: %lf\n", venus.mass);
    printf("Jupiter: %lf\n", jupiter.mass);
    printf("Saturn: %lf\n", saturn.mass);
    printf("Uranus: %lf\n", uranus.mass);
    printf("Neptune: %lf\n", neptune.mass);

    printf("---------------------------------\n");
    printf("Position of the planets\n");
    printf("---------------------------------\n");
    printf("Earth: %lf, %lf, %lf\n", earth.x, earth.y, earth.z);
    printf("Mars: %lf, %lf, %lf\n", mars.x, mars.y, mars.z);
    printf("Venus: %lf, %lf, %lf\n", venus.x, venus.y, venus.z);
    printf("Jupiter: %lf, %lf, %lf\n", jupiter.x, jupiter.y, jupiter.z);
    printf("Saturn: %lf, %lf, %lf\n", saturn.x, saturn.y, saturn.z);
    printf("Uranus: %lf, %lf, %lf\n", uranus.x, uranus.y, uranus.z);
    printf("Neptune: %lf, %lf, %lf\n", neptune.x, neptune.y, neptune.z);

    printf("---------------------------------\n");
    printf("Distance between the planets\n");
    printf("---------------------------------\n");
    printf("Earth-Mars: %lf\n", distance(earth, mars));
    printf("Mars-Venus: %lf\n", distance(mars, venus));
    printf("Venus-Jupiter: %lf\n", distance(venus, jupiter));
    printf("Jupiter-Saturn: %lf\n", distance(jupiter, saturn));
    printf("Saturn-Uranus: %lf\n", distance(saturn, uranus));
    printf("Uranus-Neptune: %lf\n", distance(uranus, neptune));

    return 0;
}