//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_STARS 1000000000
#define MAX_PLANETS 10000000
#define MAX_CIVILIZATIONS 1000000
#define MAX_INVASIONS 1000

typedef struct {
    int x;
    int y;
    int z;
} planet_t;

typedef struct {
    int id;
    planet_t planet;
    int population;
    int technology_level;
} civilization_t;

typedef struct {
    int id;
    civilization_t civilization;
    int target_civilization_id;
    int time_until_invasion;
} invasion_t;

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of stars
    planet_t stars[MAX_STARS];
    for (int i = 0; i < MAX_STARS; i++) {
        stars[i].x = rand() % 1000000;
        stars[i].y = rand() % 1000000;
        stars[i].z = rand() % 1000000;
    }

    // Create an array of planets
    planet_t planets[MAX_PLANETS];
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].x = stars[rand() % MAX_STARS].x;
        planets[i].y = stars[rand() % MAX_STARS].y;
        planets[i].z = stars[rand() % MAX_STARS].z;
    }

    // Create an array of civilizations
    civilization_t civilizations[MAX_CIVILIZATIONS];
    for (int i = 0; i < MAX_CIVILIZATIONS; i++) {
        civilizations[i].id = i;
        civilizations[i].planet = planets[rand() % MAX_PLANETS];
        civilizations[i].population = rand() % 10000000;
        civilizations[i].technology_level = rand() % 10;
    }

    // Create an array of invasions
    invasion_t invasions[MAX_INVASIONS];
    for (int i = 0; i < MAX_INVASIONS; i++) {
        invasions[i].id = i;
        invasions[i].civilization = civilizations[rand() % MAX_CIVILIZATIONS];
        invasions[i].target_civilization_id = civilizations[rand() % MAX_CIVILIZATIONS].id;
        invasions[i].time_until_invasion = rand() % 1000;
    }

    // Calculate the probability of an alien invasion
    double probability = 0.0;
    for (int i = 0; i < MAX_INVASIONS; i++) {
        if (invasions[i].time_until_invasion <= 0) {
            probability += 1.0 / MAX_INVASIONS;
        }
    }

    // Print the probability of an alien invasion
    printf("The probability of an alien invasion is %f\n", probability);

    return 0;
}