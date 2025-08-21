//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ALIEN_SIGHTINGS 100
#define ALIEN_SIGHTING_PROBABILITY 0.01
#define NUM_PLANETS 10

typedef struct {
    double longitude;
    double latitude;
} planet;

planet planets[NUM_PLANETS];

double calculateProbabilityOfInvasion(void) {
    int numSightings = 0;
    double totalProbability = 0.0;

    srand(time(NULL));

    for (int i = 0; i < MAX_ALIEN_SIGHTINGS; i++) {
        double randomLongitude = (double) rand() / RAND_MAX * 360.0;
        double randomLatitude = (double) rand() / RAND_MAX * 180.0;

        int planetIndex = floor(sqrt(pow(randomLongitude, 2.0) + pow(randomLatitude, 2.0)) * NUM_PLANETS / M_PI);

        if (planets[planetIndex].longitude == randomLongitude && planets[planetIndex].latitude == randomLatitude) {
            numSightings++;
            totalProbability += ALIEN_SIGHTING_PROBABILITY;
        }
    }

    return totalProbability / MAX_ALIEN_SIGHTINGS;
}

void initializePlanets(void) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].longitude = (i % 2 == 0) ? (i / 2.0) * 180.0 : (i / 2.0 + 0.5) * 180.0;
        planets[i].latitude = (double) rand() / RAND_MAX * 180.0;
    }
}

int main() {
    initializePlanets();

    int numInvasionAttempts = 0;
    double invasionProbability = 0.0;

    while (invasionProbability < 0.5 && numInvasionAttempts < 100) {
        invasionProbability = calculateProbabilityOfInvasion();
        numInvasionAttempts++;
        printf("Invasion probability: %.2f%%\n", invasionProbability * 100.0);
    }

    if (invasionProbability >= 0.5) {
        printf("ALIEN INVASION DETECTED!\n");
    } else {
        printf("No alien invasion detected.\n");
    }

    return 0;
}