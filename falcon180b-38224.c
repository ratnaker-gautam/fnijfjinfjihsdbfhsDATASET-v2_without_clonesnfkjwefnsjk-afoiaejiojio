//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define INVASION_THRESHOLD 75
#define INVASION_PROBABILITY 0.5

typedef struct {
    int x;
    int y;
    int z;
} Vector3D;

typedef struct {
    Vector3D position;
    int speed;
} Alien;

void initializeAliens(Alien aliens[], int numAliens) {
    for (int i = 0; i < numAliens; i++) {
        aliens[i].position.x = rand() % 1000;
        aliens[i].position.y = rand() % 1000;
        aliens[i].position.z = rand() % 1000;
        aliens[i].speed = rand() % 10 + 1;
    }
}

int countAliensWithinRange(Alien aliens[], int numAliens, Vector3D position, int range) {
    int count = 0;
    for (int i = 0; i < numAliens; i++) {
        if (distance(aliens[i].position, position) <= range) {
            count++;
        }
    }
    return count;
}

int distance(Vector3D a, Vector3D b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2) + pow(a.z - b.z, 2));
}

int main() {
    srand(time(NULL));
    Alien aliens[MAX_ALIENS];
    int numAliens = rand() % MAX_ALIENS + 1;
    initializeAliens(aliens, numAliens);

    int invasionCount = 0;
    while (invasionCount < INVASION_THRESHOLD) {
        Vector3D playerPosition = {0, 0, 0};
        invasionCount = countAliensWithinRange(aliens, numAliens, playerPosition, 100);
        if (invasionCount < INVASION_THRESHOLD && rand() % 100 < INVASION_PROBABILITY) {
            Alien newAlien;
            newAlien.position.x = rand() % 1000;
            newAlien.position.y = rand() % 1000;
            newAlien.position.z = rand() % 1000;
            newAlien.speed = rand() % 10 + 1;
            aliens[numAliens++] = newAlien;
        }
    }

    printf("The aliens have invaded with a force of %d!\n", numAliens);
    return 0;
}