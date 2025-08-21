//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 100
#define MAX_DISTANCE 1000
#define MAX_ATTEMPTS 1000
#define EARTH_RADIUS 6371
#define PI 3.14159

struct Alien {
    double x;
    double y;
    double z;
    double distance;
};

void generateAlien(struct Alien* alien) {
    alien->x = rand() % MAX_DISTANCE - MAX_DISTANCE / 2;
    alien->y = rand() % MAX_DISTANCE - MAX_DISTANCE / 2;
    alien->z = rand() % MAX_DISTANCE - MAX_DISTANCE / 2;
    alien->distance = sqrt(pow(alien->x, 2) + pow(alien->y, 2) + pow(alien->z, 2));
}

int isAlienOnEarth(struct Alien alien) {
    return alien.distance <= EARTH_RADIUS;
}

int main() {
    srand(time(NULL));

    int numAliens = rand() % MAX_ALIENS + 1;
    struct Alien aliens[numAliens];

    for (int i = 0; i < numAliens; i++) {
        generateAlien(&aliens[i]);
    }

    int numAttempts = 0;
    while (numAttempts < MAX_ATTEMPTS) {
        for (int i = 0; i < numAliens; i++) {
            if (isAlienOnEarth(aliens[i])) {
                printf("Alien %d has landed on Earth!\n", i + 1);
                return 0;
            }
        }
        numAttempts++;
    }

    printf("No alien has landed on Earth after %d attempts.\n", MAX_ATTEMPTS);

    return 0;
}