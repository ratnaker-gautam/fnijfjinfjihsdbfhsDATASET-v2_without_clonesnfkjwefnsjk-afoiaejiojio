//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371 // in km
#define EARTH_CIRCUMFERENCE 40075 // in km
#define NUM_CITIES 1000
#define NUM_ALIENS 10

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

Circle earth;

void init() {
    srand(time(NULL));
    earth.center.x = 0;
    earth.center.y = 0;
    earth.radius = EARTH_RADIUS;
}

void generateCities() {
    for (int i = 0; i < NUM_CITIES; i++) {
        Point city;
        city.x = rand() % (int)earth.radius - earth.radius / 2;
        city.y = rand() % (int)earth.radius - earth.radius / 2;
        printf("City %d: (%f, %f)\n", i + 1, city.x, city.y);
    }
}

int main() {
    init();
    generateCities();

    int numAliensLeft = NUM_ALIENS;
    while (numAliensLeft > 0) {
        Point alien;
        alien.x = rand() % (int)earth.radius - earth.radius / 2;
        alien.y = rand() % (int)earth.radius - earth.radius / 2;

        double dist = sqrt(pow(alien.x - earth.center.x, 2) + pow(alien.y - earth.center.y, 2));

        if (dist <= earth.radius / 2) {
            printf("Alien %d has invaded Earth at (%f, %f)!\n", NUM_ALIENS - numAliensLeft + 1, alien.x, alien.y);
            numAliensLeft--;
        }
    }

    return 0;
}