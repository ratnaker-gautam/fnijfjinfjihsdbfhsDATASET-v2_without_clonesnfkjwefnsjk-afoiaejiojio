//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TRIES 1000
#define NUM_ALIENS 10000
#define NUM_DIMENSIONS 3
#define NUM_TRIES 100
#define MIN_DISTANCE 0.1
#define MAX_DISTANCE 100.0

struct Vector {
    double x, y, z;
};

struct Alien {
    struct Vector position;
    double radius;
};

void initializeAliens(struct Alien aliens[], int numAliens) {
    for (int i = 0; i < numAliens; i++) {
        aliens[i].position.x = rand() % 1000 - 500;
        aliens[i].position.y = rand() % 1000 - 500;
        aliens[i].position.z = rand() % 1000 - 500;
        aliens[i].radius = rand() % 50 + 1;
    }
}

int isInvasionPossible(struct Alien aliens[], int numAliens, double planetRadius) {
    int numInvaders = 0;
    for (int i = 0; i < numAliens; i++) {
        double distance = sqrt(pow(aliens[i].position.x - planetRadius, 2) +
                              pow(aliens[i].position.y - planetRadius, 2) +
                              pow(aliens[i].position.z - planetRadius, 2));
        if (distance >= MIN_DISTANCE && distance <= MAX_DISTANCE) {
            numInvaders++;
        }
    }
    return numInvaders >= NUM_ALIENS / 2;
}

int main() {
    srand(time(NULL));
    struct Alien aliens[NUM_ALIENS];
    initializeAliens(aliens, NUM_ALIENS);
    double planetRadius = 6371.0; // Earth's radius in km
    int numInvaders = 0;
    for (int i = 0; i < MAX_TRIES; i++) {
        if (isInvasionPossible(aliens, NUM_ALIENS, planetRadius)) {
            numInvaders++;
        }
    }
    double probability = (double)numInvaders / MAX_TRIES;
    printf("The probability of an alien invasion is %.2f%%\n", probability * 100);
    return 0;
}