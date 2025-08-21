//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIES 100
#define MAX_INVADERS 100
#define MIN_INVADERS 1
#define EARTH_POPULATION 7000000000
#define INVADER_POPULATION 1000000
#define INVADER_TECH_LEVEL 10
#define EARTH_TECH_LEVEL 7
#define INVADER_STRENGTH (INVADER_POPULATION * INVADER_TECH_LEVEL)
#define EARTH_STRENGTH (EARTH_POPULATION * EARTH_TECH_LEVEL)
#define INVASION_THRESHOLD (EARTH_STRENGTH * 0.75)
#define MIN_INVADER_STRENGTH (INVADER_POPULATION * 5)
#define MAX_INVADER_STRENGTH (INVADER_POPULATION * 15)
#define INVASION_CHANCE (INVADER_STRENGTH / EARTH_STRENGTH)

int main() {
    srand(time(NULL));

    int numInvaders = rand() % (MAX_INVADERS - MIN_INVADERS + 1) + MIN_INVADERS;
    int numTries = 0;
    int invasionSuccess = 0;

    printf("The alien invasion force consists of %d invaders.\n", numInvaders);

    while (numTries < MAX_TRIES &&!invasionSuccess) {
        int invaderStrength = rand() % (MAX_INVADER_STRENGTH - MIN_INVADER_STRENGTH + 1) + MIN_INVADER_STRENGTH;
        float invasionChance = (float)invaderStrength / EARTH_STRENGTH;

        if (invasionChance >= INVASION_CHANCE) {
            invasionSuccess = 1;
        } else {
            printf("Invasion attempt #%d failed.\n", ++numTries);
        }

        if (numTries == MAX_TRIES) {
            printf("The invasion has been repelled after %d attempts.\n", MAX_TRIES);
        }
    }

    if (invasionSuccess) {
        printf("The alien invasion has succeeded.\n");
    } else {
        printf("The alien invasion has been repelled.\n");
    }

    return 0;
}