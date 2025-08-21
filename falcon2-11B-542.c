//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct planet {
    double x;
    double y;
    double z;
    double mass;
    char name[20];
};

int main() {
    struct planet earth, mars, jupiter;
    double distance;

    srand(time(NULL));

    earth.x = 0.0;
    earth.y = 0.0;
    earth.z = 0.0;
    earth.mass = 5.972e24;
    strcpy(earth.name, "Earth");

    mars.x = 1.524e11;
    mars.y = -2.537e11;
    mars.z = 0.0;
    mars.mass = 6.418e23;
    strcpy(mars.name, "Mars");

    jupiter.x = 7.782e11;
    jupiter.y = -1.471e11;
    jupiter.z = 0.0;
    jupiter.mass = 1.898e27;
    strcpy(jupiter.name, "Jupiter");

    distance = 0.0;

    while (distance < 1.0) {
        earth.x += distance * sqrt(earth.mass) / (earth.mass + mars.mass);
        earth.y += distance * sqrt(earth.mass) / (earth.mass + mars.mass);
        earth.z += distance * sqrt(earth.mass) / (earth.mass + mars.mass);

        mars.x -= distance * sqrt(earth.mass) / (earth.mass + mars.mass);
        mars.y -= distance * sqrt(earth.mass) / (earth.mass + mars.mass);
        mars.z -= distance * sqrt(earth.mass) / (earth.mass + mars.mass);

        jupiter.x -= distance * sqrt(earth.mass) / (earth.mass + mars.mass);
        jupiter.y -= distance * sqrt(earth.mass) / (earth.mass + mars.mass);
        jupiter.z -= distance * sqrt(earth.mass) / (earth.mass + mars.mass);

        distance += 0.01;
    }

    printf("Earth's position: (%f, %f, %f)\n", earth.x, earth.y, earth.z);
    printf("Mars's position: (%f, %f, %f)\n", mars.x, mars.y, mars.z);
    printf("Jupiter's position: (%f, %f, %f)\n", jupiter.x, jupiter.y, jupiter.z);

    return 0;
}