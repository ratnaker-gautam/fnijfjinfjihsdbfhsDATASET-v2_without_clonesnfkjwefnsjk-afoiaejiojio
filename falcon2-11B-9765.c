//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct planet {
    float mass;
    float radius;
    float x;
    float y;
    float z;
    float velocityX;
    float velocityY;
    float velocityZ;
};

float gravitationalConstant = 6.67430e-11;

struct planet createPlanet(float mass, float radius, float x, float y, float z) {
    struct planet newPlanet;
    newPlanet.mass = mass;
    newPlanet.radius = radius;
    newPlanet.x = x;
    newPlanet.y = y;
    newPlanet.z = z;
    newPlanet.velocityX = 0;
    newPlanet.velocityY = 0;
    newPlanet.velocityZ = 0;
    return newPlanet;
}

void simulateGravity(struct planet* planets, int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        for (int j = i + 1; j < numPlanets; j++) {
            float distance = sqrt(pow(planets[i].x - planets[j].x, 2) + pow(planets[i].y - planets[j].y, 2) + pow(planets[i].z - planets[j].z, 2));
            float force = gravitationalConstant * planets[i].mass * planets[j].mass / distance;
            planets[i].velocityX += force * planets[i].x / planets[i].mass / distance;
            planets[i].velocityY += force * planets[i].y / planets[i].mass / distance;
            planets[i].velocityZ += force * planets[i].z / planets[i].mass / distance;
            planets[j].velocityX -= force * planets[j].x / planets[j].mass / distance;
            planets[j].velocityY -= force * planets[j].y / planets[j].mass / distance;
            planets[j].velocityZ -= force * planets[j].z / planets[j].mass / distance;
        }
    }
}

int main() {
    struct planet earth = createPlanet(5.972e24, 6371, 0, 0, 0);
    struct planet moon = createPlanet(7.347e22, 1738, 0, 0, 0);
    struct planet sun = createPlanet(1.989e30, 695700, 0, 0, 0);
    struct planet mercury = createPlanet(3.302e23, 2439, 0, 0, 0);
    struct planet venus = createPlanet(4.867e24, 6052, 0, 0, 0);
    struct planet mars = createPlanet(6.418e23, 3390, 0, 0, 0);
    struct planet jupiter = createPlanet(1.898e27, 69911, 0, 0, 0);
    struct planet saturn = createPlanet(5.685e26, 60268, 0, 0, 0);
    struct planet uranus = createPlanet(8.683e25, 25560, 0, 0, 0);
    struct planet neptune = createPlanet(1.024e26, 24764, 0, 0, 0);

    struct planet* planets[9] = {&earth, &moon, &sun, &mercury, &venus, &mars, &jupiter, &saturn, &uranus};
    int numPlanets = 9;

    simulateGravity(planets, numPlanets);

    for (int i = 0; i < numPlanets; i++) {
        printf("Planet %d: (%f, %f, %f) velocity: (%f, %f, %f)\n", i, planets[i]->x, planets[i]->y, planets[i]->z, planets[i]->velocityX, planets[i]->velocityY, planets[i]->velocityZ);
    }

    return 0;
}