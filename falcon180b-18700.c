//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIALS 1000000
#define MAX_DIMENSIONS 5
#define MAX_ALIENS 100

typedef struct {
    int id;
    float x, y, z;
} Alien;

Alien aliens[MAX_ALIENS];

float minDistance(float x, float y, float z) {
    float min = 1000000;
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].id == 1) {
            float distance = sqrt(pow(aliens[i].x - x, 2) + pow(aliens[i].y - y, 2) + pow(aliens[i].z - z, 2));
            if (distance < min) {
                min = distance;
            }
        }
    }
    return min;
}

int main() {
    srand(time(NULL));
    int numAliens = rand() % MAX_ALIENS;
    for (int i = 0; i < numAliens; i++) {
        aliens[i].id = 1;
        aliens[i].x = rand() % 100000;
        aliens[i].y = rand() % 100000;
        aliens[i].z = rand() % 100000;
    }
    int numTrials = 0;
    int numInvasions = 0;
    while (numTrials < MAX_TRIALS) {
        float x = rand() % 100000;
        float y = rand() % 100000;
        float z = rand() % 100000;
        float minDistance = 1000000;
        for (int i = 0; i < numAliens; i++) {
            if (aliens[i].id == 1) {
                float distance = sqrt(pow(aliens[i].x - x, 2) + pow(aliens[i].y - y, 2) + pow(aliens[i].z - z, 2));
                if (distance < minDistance) {
                    minDistance = distance;
                }
            }
        }
        if (minDistance < 10000) {
            numInvasions++;
        }
        numTrials++;
    }
    float invasionProbability = ((float) numInvasions / numTrials) * 100;
    printf("The probability of an alien invasion is %.2f%%\n", invasionProbability);
    return 0;
}