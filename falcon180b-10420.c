//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DIMENSIONS 10

typedef struct {
    int x;
    int y;
    int z;
} Vector;

typedef struct {
    int numDimensions;
    Vector dimensions[MAX_DIMENSIONS];
} Universe;

Universe createUniverse(int numDimensions, int maxValue) {
    Universe u = {.numDimensions = numDimensions};
    for (int i = 0; i < numDimensions; i++) {
        u.dimensions[i] = (Vector) {.x = rand() % maxValue,.y = rand() % maxValue,.z = rand() % maxValue};
    }
    return u;
}

int calculateDistance(Vector a, Vector b) {
    int dx = abs(a.x - b.x);
    int dy = abs(a.y - b.y);
    int dz = abs(a.z - b.z);

    return dx + dy + dz;
}

int calculateInvasionProbability(Universe u, Vector alienPosition) {
    int numInvadedCells = 0;

    for (int i = 0; i < u.numDimensions; i++) {
        for (int j = 0; j < u.numDimensions; j++) {
            int distance = calculateDistance(u.dimensions[i], alienPosition);
            if (distance <= 1000) {
                numInvadedCells++;
            }
        }
    }

    return numInvadedCells;
}

int main() {
    srand(time(NULL));

    int numDimensions = rand() % MAX_DIMENSIONS + 1;
    int maxValue = rand() % 10000 + 1;

    Universe u = createUniverse(numDimensions, maxValue);
    Vector alienPosition = (Vector) {.x = rand() % maxValue,.y = rand() % maxValue,.z = rand() % maxValue};

    int invasionProbability = calculateInvasionProbability(u, alienPosition);

    printf("Invasion probability: %d%%\n", invasionProbability * 100 / (numDimensions * numDimensions));

    return 0;
}