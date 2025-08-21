//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

// Constants
#define PI 3.14159265
#define GRAVITY 9.81

// Global variables
int numStars = 1000;
int numPlanets = 100;
int numSpacecraft = 50;
int numAliens = 10;
int numPlayers = 1;

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate stars
    srand(time(NULL));
    int numStars = 1000;
    int numPlanets = 100;
    int numSpacecraft = 50;
    int numAliens = 10;
    int numPlayers = 1;

    printf("Welcome to the C Procedural Space Adventure!\n");
    printf("This game is a procedural generated universe.\n");
    printf("You are a lone astronaut on a spaceship, exploring the vastness of space.\n");
    printf("You will encounter many different planets, stars, and alien races.\n");
    printf("Your goal is to explore as much of the universe as possible.\n");
    printf("Good luck, and may the force be with you!\n\n");

    // Generate planets
    for (int i = 0; i < numPlanets; i++) {
        int x = rand() % 1000;
        int y = rand() % 1000;
        int radius = (rand() % 10) + 1;
        printf("Planet %d has been generated at position (%d, %d) with radius %d.\n", i+1, x, y, radius);
    }

    // Generate stars
    for (int i = 0; i < numStars; i++) {
        int x = rand() % 1000;
        int y = rand() % 1000;
        int radius = (rand() % 10) + 1;
        printf("Star %d has been generated at position (%d, %d) with radius %d.\n", i+1, x, y, radius);
    }

    // Generate aliens
    for (int i = 0; i < numAliens; i++) {
        int x = rand() % 1000;
        int y = rand() % 1000;
        int radius = (rand() % 10) + 1;
        printf("Alien %d has been generated at position (%d, %d) with radius %d.\n", i+1, x, y, radius);
    }

    // Generate players
    for (int i = 0; i < numPlayers; i++) {
        int x = rand() % 1000;
        int y = rand() % 1000;
        int radius = (rand() % 10) + 1;
        printf("Player %d has been generated at position (%d, %d) with radius %d.\n", i+1, x, y, radius);
    }

    return 0;
}