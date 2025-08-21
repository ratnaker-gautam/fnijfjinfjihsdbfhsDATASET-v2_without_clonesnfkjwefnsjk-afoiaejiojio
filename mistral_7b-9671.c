//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_STARS 1000000
#define NUM_GALAXIES 100000
#define NUM_ALIEN_TYPES 5
#define MIN_DISTANCE 10
#define MAX_DISTANCE 100
#define MIN_PROBABILITY 0.01
#define MAX_PROBABILITY 0.99

typedef struct {
    double x;
    double y;
} Star;

typedef struct {
    char name[20];
    double probability;
} AlienType;

typedef struct {
    Star position;
    AlienType type;
} Alien;

void initializeStars(Star *stars) {
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i].x = (double) rand() / RAND_MAX * (MAX_DISTANCE - MIN_DISTANCE) + MIN_DISTANCE;
        stars[i].y = (double) rand() / RAND_MAX * (MAX_DISTANCE - MIN_DISTANCE) + MIN_DISTANCE;
    }
}

void initializeAlienTypes(AlienType *alienTypes) {
    for (int i = 0; i < NUM_ALIEN_TYPES; i++) {
        sprintf(alienTypes[i].name, "Type %d", i + 1);
        alienTypes[i].probability = (double) rand() / RAND_MAX * (MAX_PROBABILITY - MIN_PROBABILITY) + MIN_PROBABILITY;
    }
}

void initializeAliens(Alien *aliens, Star *stars, AlienType *alienTypes) {
    for (int i = 0; i < NUM_STARS; i++) {
        Alien alien;
        alien.position = stars[i];
        alien.type = alienTypes[rand() % NUM_ALIEN_TYPES];
        aliens[i] = alien;
    }
}

void printAliens(Alien *aliens) {
    for (int i = 0; i < NUM_STARS; i++) {
        printf("Star (%lf, %lf) is inhabited by %s with probability %lf\n", aliens[i].position.x, aliens[i].position.y, aliens[i].type.name, aliens[i].type.probability);
    }
}

int main() {
    srand(time(NULL));

    Star stars[NUM_STARS];
    AlienType alienTypes[NUM_ALIEN_TYPES];
    Alien aliens[NUM_STARS];

    initializeStars(stars);
    initializeAlienTypes(alienTypes);
    initializeAliens(aliens, stars, alienTypes);
    printAliens(aliens);

    return 0;
}