//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIES 1000
#define MAX_INVADERS 100
#define INVADER_POINTS 5
#define PLANET_POINTS 3
#define PLANET_LIVES 5
#define PLANET_SIZE 10
#define PLANET_DEATH 0

int main() {
    srand(time(NULL));

    // Initialize game variables
    int invaderCount = 0;
    int planetLives = PLANET_LIVES;
    int planetSize = PLANET_SIZE;
    int planetDeaths = 0;
    int invaderPoints = 0;
    int tries = 0;

    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("Let's see how long you can survive against the alien invaders!\n");

    // Main game loop
    while (planetLives > 0 && tries < MAX_TRIES) {
        // Print current game state
        printf("Current game state:\n");
        printf("Invader count: %d\n", invaderCount);
        printf("Planet size: %d\n", planetSize);
        printf("Planet lives: %d\n", planetLives);
        printf("Invader points: %d\n", invaderPoints);
        printf("Tries: %d\n", tries + 1); // Add 1 to include current try

        // Determine if an invader has landed
        if (rand() % 2 == 0) {
            printf("An invader has landed on the planet!\n");
            planetSize--;
            tries++;
        } else {
            printf("No invader has landed on the planet.\n");
        }

        // Determine if the planet has been destroyed
        if (planetSize == PLANET_DEATH) {
            printf("The planet has been destroyed by the invaders!\n");
            planetLives = PLANET_DEATH;
        }

        // Determine if the player has defeated an invader
        if (rand() % 5 == 0) {
            printf("You have defeated an invader!\n");
            invaderCount--;
            invaderPoints += INVADER_POINTS;
        } else {
            printf("You have not defeated an invader.\n");
        }

        // Determine if the player has lost all lives
        if (planetLives == PLANET_DEATH) {
            printf("You have lost all your lives!\n");
            break;
        }

        // Increase the invader count for the next try
        invaderCount++;

        // Increase the try count
        tries++;
    }

    // Print final game results
    printf("Game over!\n");
    if (planetLives > 0) {
        printf("You have survived the alien invasion!\n");
    } else {
        printf("You have been defeated by the alien invaders.\n");
    }
    printf("Final game state:\n");
    printf("Invader count: %d\n", invaderCount);
    printf("Planet size: %d\n", planetSize);
    printf("Planet lives: %d\n", planetLives);
    printf("Invader points: %d\n", invaderPoints);
    printf("Tries: %d\n", tries);

    return 0;
}