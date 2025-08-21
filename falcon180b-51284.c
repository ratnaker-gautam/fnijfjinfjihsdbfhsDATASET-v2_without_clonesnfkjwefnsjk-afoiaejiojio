//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_TRIALS 1000000
#define NUM_ALIENS 100

typedef struct {
    int x;
    int y;
} Point;

void generateRandomPoint(Point *p) {
    p->x = rand() % 1000;
    p->y = rand() % 1000;
}

int inBounds(Point p, int width, int height) {
    return (p.x >= 0 && p.x < width && p.y >= 0 && p.y < height);
}

int countAliens(Point aliens[], int numAliens, Point earth) {
    int count = 0;
    for (int i = 0; i < numAliens; i++) {
        if (inBounds(aliens[i], 1000, 1000)) {
            int dx = aliens[i].x - earth.x;
            int dy = aliens[i].y - earth.y;
            if (dx * dx + dy * dy <= 1000000) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    srand(time(NULL));

    Point earth = {500, 500};
    Point aliens[NUM_ALIENS];
    for (int i = 0; i < NUM_ALIENS; i++) {
        generateRandomPoint(&aliens[i]);
    }

    int numTrials = 0;
    int numInvasions = 0;

    while (numTrials < NUM_TRIALS) {
        numTrials++;
        int numAliensInRange = countAliens(aliens, NUM_ALIENS, earth);
        if (numAliensInRange > 0) {
            numInvasions++;
        }
    }

    printf("After %d trials, there were %d alien invasions.\n", NUM_TRIALS, numInvasions);

    return 0;
}