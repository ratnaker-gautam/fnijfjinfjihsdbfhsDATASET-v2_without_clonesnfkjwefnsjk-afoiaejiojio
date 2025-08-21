//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Map data
char map[HEIGHT][WIDTH];

// Player position
int playerX, playerY;

// Destination
int destX, destY;

// Directions
enum direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

// Function to generate a random map
void generateMap() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 10 == 0) {
                map[y][x] = '#';
            } else {
                map[y][x] = ' ';
            }
        }
    }
}

// Function to print the map
void printMap() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == playerX && y == playerY) {
                printf("@");
            } else if (x == destX && y == destY) {
                printf("D");
            } else {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}

// Function to get a random direction
enum direction getRandomDirection() {
    return rand() % 4;
}

// Function to move the player
void movePlayer(enum direction direction) {
    switch (direction) {
    case NORTH:
        if (playerY > 0) {
            playerY--;
        }
        break;
    case EAST:
        if (playerX < WIDTH - 1) {
            playerX++;
        }
        break;
    case SOUTH:
        if (playerY < HEIGHT - 1) {
            playerY++;
        }
        break;
    case WEST:
        if (playerX > 0) {
            playerX--;
        }
        break;
    }
}

// Function to check if the player has reached the destination
int hasReachedDestination() {
    return playerX == destX && playerY == destY;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the map
    generateMap();

    // Set the player's starting position
    playerX = 0;
    playerY = 0;

    // Set the destination
    destX = WIDTH - 1;
    destY = HEIGHT - 1;

    // Main game loop
    while (!hasReachedDestination()) {
        // Print the map
        printMap();

        // Get a random direction
        enum direction direction = getRandomDirection();

        // Move the player
        movePlayer(direction);
    }

    // Print the final map
    printMap();

    // Print the message "You have reached your destination!"
    printf("You have reached your destination!\n");

    return 0;
}