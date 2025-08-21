//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_STARS 1000000
#define NUM_ALIENS 100
#define NUM_PLANETS 10
#define MIN_DISTANCE 5
#define MAX_DISTANCE 50
#define MIN_PROBABILITY 0.001
#define MAX_PROBABILITY 0.999

typedef struct {
    double distance;
    double probability;
} Star;

void initializeStars(Star *stars) {
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i].distance = (double) rand() / RAND_MAX * (MAX_DISTANCE - MIN_DISTANCE + 1) + MIN_DISTANCE;
        stars[i].probability = (double) rand() / RAND_MAX * (MAX_PROBABILITY - MIN_PROBABILITY + 1) + MIN_PROBABILITY;
    }
}

void findNearbyAliens(Star *stars, double *numAliens, double *totalProbability, Star *nearestStars) {
    double smallestProbability = MAX_PROBABILITY;
    int nearestIndex = -1;

    for (int i = 0; i < NUM_STARS; i++) {
        if (stars[i].probability > MIN_PROBABILITY && stars[i].distance < *numAliens * 2.5) {
            double probabilityWithDistance = stars[i].probability / pow(stars[i].distance, 2);
            if (probabilityWithDistance < smallestProbability) {
                smallestProbability = probabilityWithDistance;
                *numAliens = stars[i].distance;
                *totalProbability += probabilityWithDistance;
                nearestStars[0] = stars[i];
            }
        }
    }
}

void printResults(double numAliens, double totalProbability) {
    printf("Number of nearby alien planets: %.2f\n", numAliens);
    printf("Total probability of invasion: %.6f\n", totalProbability);
}

int main() {
    srand(time(NULL));

    Star stars[NUM_STARS];
    Star nearestStars[NUM_ALIENS];
    double numAliens, totalProbability;

    initializeStars(stars);
    findNearbyAliens(stars, &numAliens, &totalProbability, nearestStars);
    printResults(numAliens, totalProbability);

    return 0;
}