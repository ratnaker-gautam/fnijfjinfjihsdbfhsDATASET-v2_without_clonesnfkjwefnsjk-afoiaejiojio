//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIALS 1000000
#define NUM_ALIENS 100
#define NUM_CITIES 50

int main() {
    srand(time(NULL));

    // Initialize alien and city coordinates
    int alienX[NUM_ALIENS];
    int alienY[NUM_ALIENS];
    int cityX[NUM_CITIES];
    int cityY[NUM_CITIES];

    // Generate random coordinates for aliens and cities
    for (int i = 0; i < NUM_ALIENS; i++) {
        alienX[i] = rand() % 100;
        alienY[i] = rand() % 100;
    }

    for (int i = 0; i < NUM_CITIES; i++) {
        cityX[i] = rand() % 100;
        cityY[i] = rand() % 100;
    }

    // Calculate Euclidean distances between aliens and cities
    int minDistance = 1000;
    for (int i = 0; i < NUM_ALIENS; i++) {
        for (int j = 0; j < NUM_CITIES; j++) {
            int distance = abs(alienX[i] - cityX[j]) + abs(alienY[i] - cityY[j]);
            if (distance < minDistance) {
                minDistance = distance;
            }
        }
    }

    // Run simulations and count successful invasions
    int numInvasions = 0;
    for (int i = 0; i < MAX_TRIALS; i++) {
        for (int j = 0; j < NUM_ALIENS; j++) {
            if (abs(alienX[j] - cityX[0]) + abs(alienY[j] - cityY[0]) == minDistance) {
                numInvasions++;
                break;
            }
        }
    }

    // Calculate and print invasion probability
    double invasionProbability = (double) numInvasions / MAX_TRIALS;
    printf("Invasion probability: %.2f%%\n", invasionProbability * 100);

    return 0;
}