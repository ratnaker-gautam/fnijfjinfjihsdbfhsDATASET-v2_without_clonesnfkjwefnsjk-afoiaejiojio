//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STARS 100000
#define MAX_PLANETS 10
#define MAX_ALIENS 10

typedef struct {
    int x;
    int y;
    int z;
} Vector3D;

typedef struct {
    Vector3D position;
    float mass;
    float radius;
} Star;

typedef struct {
    Vector3D position;
    float mass;
    float radius;
    Star* star;
} Planet;

typedef struct {
    Vector3D position;
    float mass;
    float radius;
    Planet* planet;
} Alien;

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of stars
    Star stars[MAX_STARS];

    // Initialize the stars
    for (int i = 0; i < MAX_STARS; i++) {
        stars[i].position.x = rand() % 10000;
        stars[i].position.y = rand() % 10000;
        stars[i].position.z = rand() % 10000;
        stars[i].mass = rand() % 1000;
        stars[i].radius = rand() % 100;
    }

    // Create an array of planets
    Planet planets[MAX_PLANETS];

    // Initialize the planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].position.x = rand() % 10000;
        planets[i].position.y = rand() % 10000;
        planets[i].position.z = rand() % 10000;
        planets[i].mass = rand() % 1000;
        planets[i].radius = rand() % 100;
        planets[i].star = &stars[rand() % MAX_STARS];
    }

    // Create an array of aliens
    Alien aliens[MAX_ALIENS];

    // Initialize the aliens
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].position.x = rand() % 10000;
        aliens[i].position.y = rand() % 10000;
        aliens[i].position.z = rand() % 10000;
        aliens[i].mass = rand() % 1000;
        aliens[i].radius = rand() % 100;
        aliens[i].planet = &planets[rand() % MAX_PLANETS];
    }

    // Calculate the probability of an alien invasion
    int probability = 1;

    for (int i = 0; i < MAX_ALIENS; i++) {
        // Calculate the distance between the alien and the star
        int distance = sqrt(pow(aliens[i].position.x - aliens[i].planet->star->position.x, 2) +
                            pow(aliens[i].position.y - aliens[i].planet->star->position.y, 2) +
                            pow(aliens[i].position.z - aliens[i].planet->star->position.z, 2));

        // Calculate the gravitational force between the alien and the star
        double gravitationalForce = (6.674e-11 * aliens[i].mass * aliens[i].planet->star->mass) / (distance * distance);

        // Calculate the probability of the alien being pulled into the star
        int probabilityOfCollision = 1 - exp(-gravitationalForce / 10000);

        // Multiply the probabilities together
        probability *= probabilityOfCollision;
    }

    // Print the probability of an alien invasion
    printf("Probability of an alien invasion: %.2f%%\n", probability);

    return 0;
}