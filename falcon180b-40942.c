//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_TRIALS 100000
#define NUM_ALIENS 10
#define NUM_PLANETS 50
#define PLANET_RADIUS 1000
#define ALIEN_SPEED 1000
#define ALIEN_DENSITY 0.001
#define PLANET_DENSITY 0.1

struct Planet {
    int x;
    int y;
    int z;
};

struct Planet createPlanet() {
    struct Planet planet;
    planet.x = rand() % 2000 - 1000;
    planet.y = rand() % 2000 - 1000;
    planet.z = rand() % 2000 - 1000;
    return planet;
}

int isPlanetCollision(struct Planet planet1, struct Planet planet2) {
    double distance = sqrt(pow(planet1.x - planet2.x, 2) + pow(planet1.y - planet2.y, 2) + pow(planet1.z - planet2.z, 2));
    if (distance <= PLANET_RADIUS) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));

    int numAliens = 0;
    int numPlanets = 0;
    int numCollisions = 0;

    for (int i = 0; i < NUM_TRIALS; i++) {
        struct Planet planet = createPlanet();
        numPlanets++;

        if (numAliens == NUM_ALIENS) {
            break;
        }

        // Check if planet is within range of an alien
        for (int j = 0; j < numAliens; j++) {
            struct Planet alienPlanet = createPlanet();
            double distance = sqrt(pow(alienPlanet.x - planet.x, 2) + pow(alienPlanet.y - planet.y, 2) + pow(alienPlanet.z - planet.z, 2));

            if (distance <= ALIEN_SPEED * i) {
                numAliens++;
                numCollisions++;
                break;
            }
        }
    }

    double invasionProbability = (double)numCollisions / (double)(NUM_TRIALS * NUM_ALIENS * NUM_PLANETS);

    printf("Invasion probability: %.2f%%\n", invasionProbability * 100);

    return 0;
}