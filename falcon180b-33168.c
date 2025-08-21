//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIALS 1000000
#define MAX_DIMENSIONS 10
#define MAX_CREATURES 100
#define MIN_CREATURES 1
#define MAX_SPEED 100
#define MIN_SPEED 1
#define MAX_INTELLIGENCE 100
#define MIN_INTELLIGENCE 1
#define MAX_WEAPONS 100
#define MIN_WEAPONS 1
#define MAX_SHIELDS 100
#define MIN_SHIELDS 1
#define MAX_TECHNOLOGY 100
#define MIN_TECHNOLOGY 1

typedef struct {
    int dimensions;
    int creatures;
    int speed;
    int intelligence;
    int weapons;
    int shields;
    int technology;
} Alien;

void generateRandomAlien(Alien* alien) {
    alien->dimensions = rand() % MAX_DIMENSIONS + 1;
    alien->creatures = rand() % MAX_CREATURES + MIN_CREATURES;
    alien->speed = rand() % MAX_SPEED + MIN_SPEED;
    alien->intelligence = rand() % MAX_INTELLIGENCE + MIN_INTELLIGENCE;
    alien->weapons = rand() % MAX_WEAPONS + MIN_WEAPONS;
    alien->shields = rand() % MAX_SHIELDS + MIN_SHIELDS;
    alien->technology = rand() % MAX_TECHNOLOGY + MIN_TECHNOLOGY;
}

int isAlienInvading(Alien alien) {
    return alien.intelligence > 50 && alien.weapons > 50 && alien.shields > 50 && alien.technology > 50;
}

int main() {
    srand(time(NULL));

    int numInvadingAliens = 0;
    int totalAliens = 0;

    for (int i = 0; i < MAX_TRIALS; i++) {
        Alien alien;
        generateRandomAlien(&alien);
        if (isAlienInvading(alien)) {
            numInvadingAliens++;
        }
        totalAliens++;
    }

    double probability = (double)numInvadingAliens / totalAliens;

    printf("The probability of an alien invasion is %.2f%%\n", probability * 100);

    return 0;
}