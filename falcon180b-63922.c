//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of planets in the Milky Way galaxy
#define PLANETS 100000000

// Define the number of planets with life
#define LIFE_PLANETS 1000

// Define the number of planets with intelligent life
#define INTELLIGENT_PLANETS 10

int main() {
    int planets_with_life = 0;
    int planets_with_intelligent_life = 0;
    int planets_invaded = 0;
    int i;
    srand(time(NULL));

    // Simulate the existence of life on planets
    for (i = 0; i < PLANETS; i++) {
        if (rand() % 100 == 0) {
            planets_with_life++;
        }
    }

    // Simulate the existence of intelligent life on planets
    for (i = 0; i < PLANETS; i++) {
        if (rand() % 10000 == 0) {
            planets_with_intelligent_life++;
        }
    }

    // Simulate alien invasions
    for (i = 0; i < PLANETS; i++) {
        if (planets_with_intelligent_life > 0 && rand() % 100 == 0) {
            planets_invaded++;
            planets_with_intelligent_life--;
        }
    }

    // Print the results
    printf("There are %d planets in the Milky Way galaxy.\n", PLANETS);
    printf("There are %d planets with life.\n", planets_with_life);
    printf("There are %d planets with intelligent life.\n", planets_with_intelligent_life);
    printf("There have been %d alien invasions.\n", planets_invaded);

    return 0;
}